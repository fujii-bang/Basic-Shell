#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#include "tokens-Linux-x86_64/tokens.h"
#include "tokens-Linux-x86_64/vect.h"

static void execute(vect_t *tokens);
static void shellHelp(void);
static void changeDirectory(vect_t *tokens);
static bool sourceCmd(vect_t *tokens);
static bool sourceTokens(vect_t *tokens);
static bool sourceLine(const char *line);
static bool isPrevLine(const char *line);
static bool sequence(vect_t *tokens);
static bool conditionalOP(vect_t *tokens);
static bool pipeOP(vect_t *tokens);
static bool redirectOP(vect_t *tokens);
static vect_t *helper(vect_t *tokens, size_t init, size_t end);

static char *expandVariables(const char *str);
static bool backgroundOP(vect_t *tokens);


static char *prevCmd = NULL;


int main(int argc, char **argv) {
  // TODO: Implement your shell's main
  printf("Welcome to mini-shell.\n");
  bool end = false;
  char buffer[255];

  while (!end) {
  printf("shell $ ");
  fflush(stdout);
  if (fgets(buffer, 255, stdin) != NULL) {
    if (!isPrevLine(buffer)) {
      free(prevCmd);
      prevCmd = strdup(buffer);
    }

    vect_t *tokens = tokenize(buffer);


    unsigned int args = vect_size(tokens);
    if (args == 0) {
      vect_delete(tokens);
      continue;
    }

    const char *command = vect_get(tokens, 0);
    if (strcmp(command, "exit") == 0) {
      vect_delete(tokens);
      printf("Bye bye.\n");
      return 0;
    }

    if (strcmp(command, "cd") == 0) {
    changeDirectory(tokens);
    vect_delete(tokens);
    continue;
    }

    if (strcmp(command, "source") == 0) {
    bool shouldExit = sourceCmd(tokens);
    vect_delete(tokens);
    if (shouldExit) {
      printf("Bye bye.\n");
      return 0;
    }
    continue;
    }

    if (strcmp(command, "prev") == 0) {
      vect_delete(tokens);

    if (prevCmd == NULL) {
      fprintf(stderr, "No prev command\n");
      continue;
    }

    printf("%s", prevCmd);

    vect_t *pt = tokenize(prevCmd);
    if (pt != NULL) {
      bool shouldExit = false;
      if (vect_size(pt) > 0) {
        shouldExit = sourceTokens(pt);
      }
      vect_delete(pt);

      if (shouldExit) {
        printf("Bye bye.\n");
        return 0;
      }
    }

    continue;
  }  

    if (strcmp(command, "help") == 0) {
      shellHelp();
      vect_delete(tokens);
      continue;
    }

    bool exitBool = sequence(tokens);
    vect_delete(tokens);
    if (exitBool) {
      printf("Bye bye.\n");
      return 0;
    }


  } else {
    printf("Bye bye.\n");
    return 0;
  }

  
  }
  return 0;
}

static void execute(vect_t *tokens) {
  pid_t pid = fork();

    if (pid == 0) {
    size_t size = vect_size(tokens);

    char** args = malloc(sizeof(char*) * (size + 1));
    if (args == NULL) {
      perror("Malloc error");
      exit(1);
    }

    // Expand variables in arguments
    for (size_t i = 0; i < size; i++) {
      const char *origArg = (char *) vect_get(tokens, i);
      args[i] = expandVariables(origArg);
    }

    args[size] = NULL;

    execvp(args[0], args);

    fprintf(stderr, "%s: command not found\n", args[0]);
    
    // Free expanded arguments
    for (size_t i = 0; i < size; i++) {
      free(args[i]);
    }
    free(args);
    exit(1);
  }
  waitpid(pid, NULL, 0);

}

static void changeDirectory(vect_t *tokens) {

  const char *currPath = NULL;

  unsigned int args = vect_size(tokens);
  if (args >= 2) {
    currPath = vect_get(tokens, 1);
    if (currPath == NULL || currPath[0] == '\0') {
      fprintf(stderr, "Path does not exists\n");
      return;
    }
  } else {
    fprintf(stderr, "Invalid args length\n");
      return;
  }
}

static bool sourceTokens(vect_t *tokens) {
  unsigned int args = vect_size(tokens);

  const char *command = vect_get(tokens, 0);
  if (command == NULL){
    return false;
  }
  if (strcmp(command, "cd") == 0) {
    changeDirectory(tokens);
    return false;
  }
  if (strcmp(command, "source") == 0) {
    return sourceCmd(tokens);
  }
  if (strcmp(command, "prev") == 0) {
  if (prevCmd == NULL) {
    fprintf(stderr, "No prev command\n");
    return false;
  }
  printf("%s", prevCmd);
  return sourceLine(prevCmd);
  }
  if (strcmp(command, "exit") == 0) {
    return true;
  }
  if (strcmp(command, "help") == 0) {
    shellHelp();
    return false;
  }
  return sequence(tokens);
}

static bool sourceLine(const char *line) {
  vect_t *tokens = tokenize(line);
  if (vect_size(tokens) == 0) {
    vect_delete(tokens);
    return false;
  }
  bool shouldExit = sourceTokens(tokens);
  vect_delete(tokens);
  return shouldExit;
}

static bool sourceCmd(vect_t *tokens) {
  unsigned int args = vect_size(tokens);
  if (args < 2) {
    fprintf(stderr, "Invaid args size\n");
    return false;
  }
  const char *file = vect_get(tokens, 1);
  if (file == NULL || file[0] == '\0') {
    fprintf(stderr, "Invalid File\n");
    return false;
  }
  int fd = open(file, O_RDONLY);
  if (fd < 0) {
    perror("open");
    return false;
  }

  char readBuf[256];
  char lineBuf[255];
  size_t lineLen = 0;

  while (1) {
    ssize_t n = read(fd, readBuf, sizeof(readBuf));
    if (n < 0) {
      perror("read");
      close(fd);
      return false;
    }
    if (n == 0) {
      break;
    }

    for (ssize_t i = 0; i < n; i++) {
      char currIndex = readBuf[i];

      if (currIndex == '\n') {
        lineBuf[lineLen] = '\0';
        if (lineLen > 0) {
          if (sourceLine(lineBuf)) {
            close(fd);
            return true;
          }
        }
        lineLen = 0;
        continue;
      }

      if (lineLen < sizeof(lineBuf) - 1) {
        lineBuf[lineLen++] = currIndex;
      } else {
        lineBuf[lineLen] = '\0';
        if (sourceLine(lineBuf)) {
          close(fd);
          return true;
        }
        lineLen = 0;
      }
    }
  }

  if (lineLen > 0) {
    lineBuf[lineLen] = '\0';
    if (sourceLine(lineBuf)) {
      close(fd);
      return true;
    }
  }

  close(fd);
  return false;
}

static bool isPrevLine(const char *line) {
  while (*line == ' ' || *line == '\t') {
    line++;
  }

  if (strncmp(line, "prev", 4) != 0) {
    return false;
  }

  char next = line[4];
  return (next == '\0' || next == '\n' || next == '\r' || next == ' ' || next == '\t');
}

static vect_t *helper(vect_t *tokens, size_t init, size_t end) {
  vect_t *newVect = vect_new();
  for (size_t i = init; i < end; i++) {
    vect_add(newVect, vect_get(tokens, i));
  }
  return newVect;
}

static char *expandVariables(const char *str) {
  if (str == NULL) return NULL;
  
  // Check if string contains $
  if (strchr(str, '$') == NULL) {
    return strdup(str);
  }
  
  size_t resultSize = 1024;
  char *result = malloc(resultSize);
  if (result == NULL) {
    return strdup(str);
  }
  
  size_t resultLen = 0;
  for (size_t i = 0; str[i] != '\0'; i++) {
    if (str[i] == '$') {
      // Extract variable name
      size_t varStart = i + 1;
      size_t varEnd = varStart;
      while (str[varEnd] != '\0' && 
             (isalnum(str[varEnd]) || str[varEnd] == '_')) {
        varEnd++;
      }
      
      if (varEnd > varStart) {
        // Extract variable name
        char varName[256];
        strncpy(varName, &str[varStart], varEnd - varStart);
        varName[varEnd - varStart] = '\0';
        
        // Get variable value
        const char *varValue = getenv(varName);
        if (varValue != NULL) {
          size_t valueLen = strlen(varValue);
          if (resultLen + valueLen >= resultSize) {
            resultSize = resultLen + valueLen + 256;
            char *newResult = realloc(result, resultSize);
            if (newResult == NULL) {
              free(result);
              return strdup(str);
            }
            result = newResult;
          }
          strcpy(&result[resultLen], varValue);
          resultLen += valueLen;
        }
        
        i = varEnd - 1;
      } else {
        // No valid variable name, just copy the $
        if (resultLen + 1 >= resultSize) {
          resultSize += 256;
          char *newResult = realloc(result, resultSize);
          if (newResult == NULL) {
            free(result);
            return strdup(str);
          }
          result = newResult;
        }
        result[resultLen++] = '$';
      }
    } else {
      // Regular character
      if (resultLen + 1 >= resultSize) {
        resultSize += 256;
        char *newResult = realloc(result, resultSize);
        if (newResult == NULL) {
          free(result);
          return strdup(str);
        }
        result = newResult;
      }
      result[resultLen++] = str[i];
    }
  }
  
  result[resultLen] = '\0';
  return result;
}

static bool backgroundOP(vect_t *tokens) {
  int size = (int) vect_size(tokens);
  bool runInBackground = false;
  int lastIndex = size;
  
  // Check if last token is &
  if (size > 0) {
    const char *lastToken = vect_get(tokens, size - 1);
    if (lastToken != NULL && strcmp(lastToken, "&") == 0) {
      runInBackground = true;
      lastIndex = size - 1;
    }
  }
  
  if (lastIndex == 0) {
    return false;
  }
  
  vect_t *cmdTokens = helper(tokens, 0, lastIndex);
  
  bool exitBool = false;
  if (runInBackground) {
    pid_t bgPid = fork();
    if (bgPid == 0) {
      // Child process runs the command
      exitBool = conditionalOP(cmdTokens);
      exit(exitBool ? 1 : 0);
    }
    // Parent continues immediately
    printf("[%d]\n", bgPid);
  } else {
    exitBool = conditionalOP(cmdTokens);
  }
  
  vect_delete(cmdTokens);
  return exitBool;
}

static bool conditionalOP(vect_t *tokens) {
  int size = (int) vect_size(tokens);
  int condIndex = -1;
  const char *condOp = NULL;
  
  // Find first && or || operator
  for (int i = 0; i < size; i++) {
    const char *curr = vect_get(tokens, i);
    if (curr != NULL && (strcmp(curr, "&&") == 0 || strcmp(curr, "||") == 0)) {
      condIndex = i;
      condOp = curr;
      break;
    }
  }
  
  if (condIndex == -1) {
    return pipeOP(tokens);
  }
  
  // Split at conditional operator
  vect_t *left = helper(tokens, 0, condIndex);
  vect_t *right = helper(tokens, condIndex + 1, size);
  
  bool leftResult = pipeOP(left);
  bool rightResult = false;
  
  if (strcmp(condOp, "&&") == 0) {
    // Execute right only if left succeeded
    if (!leftResult) {
      rightResult = pipeOP(right);
    }
  } else {
    // Execute right only if left failed
    if (leftResult) {
      rightResult = pipeOP(right);
    }
  }
  
  vect_delete(left);
  vect_delete(right);
  
  return rightResult;
}


static bool sequence(vect_t *tokens) {
  size_t init = 0;
  size_t size = vect_size(tokens);

  for (size_t i = 0; i < size; i++) {
    const char *curr = vect_get(tokens, i);
    if (curr != NULL && strcmp(curr, ";") == 0) {
      if (i > init) {
        vect_t *split = helper(tokens, init, i);
        bool exitBool = backgroundOP(split);
        vect_delete(split);
        if (exitBool) {
          return true;
        }
      }
      init = i + 1;
    }
  }
  
  if (init < size) {
    vect_t *split = helper(tokens, init, size);
    bool exitBool = backgroundOP(split);
    vect_delete(split);
    return exitBool;
  } else {
    return false;
  }
}

static void shellHelp(void) {
  printf("Commands\n");
  printf("exit: Exits shell\n");
  printf("cd [path]: Changes current path to [path]\n");
  printf("prev: Print and execute the last command\n");
  printf("help: Prints this block\n");
  printf("source [file]: Executes command(s) from [file]\n");
  printf("\nOperators\n");
  printf(";  : Command separator (execute sequentially)\n");
  printf("|  : Pipe operator (pass output of left to input of right)\n");
  printf("<  : Input redirection\n");
  printf(">  : Output redirection (overwrite)\n");
  printf(">> : Output redirection (append)\n");
  printf("&&: Execute right only if left succeeds\n");
  printf("|| : Execute right only if left fails\n");
  printf("&  : Run command in background\n");
  printf("\nVariables\n");
  printf("$VAR: Expand environment variable\n");
}

static bool pipeOP(vect_t *tokens) {
  int size = (int) vect_size(tokens);
  int index = -1;
  for (int i = 0; i < size; i++) {
    const char *curr = vect_get(tokens, i);
    if (curr != NULL && strcmp(curr , "|") == 0) {
      index = i;
      break;
    }
  }
  if (index == -1) {
    return redirectOP(tokens);
  }

  vect_t *left = helper(tokens, 0, index);
  vect_t *right = helper(tokens, index + 1,  size);

  pid_t pidRight = fork();

  if (pidRight == 0) {
    int pipeFrom[2];
    if (pipe(pipeFrom) == -1) {
      perror("error with pipe");
      exit(1);
    }

    pid_t pidLeft = fork();

    if (pidLeft == 0) {
      close(pipeFrom[0]);
      dup2(pipeFrom[1], 1);
      close(pipeFrom[1]);
      redirectOP(left);
      exit(0);
    }

    close(pipeFrom[1]);
    dup2(pipeFrom[0], 0);
    close(pipeFrom[0]);
    pipeOP(right);
    waitpid(pidLeft, NULL, 0);
    exit(0);
  }

  vect_delete(left);
  vect_delete(right);

  waitpid(pidRight, NULL, 0);
  return false;
}

static bool redirectOP(vect_t *tokens) {
  int size = (int) vect_size(tokens);
  if (size == 0) {
    return false;
  }

  const char *input = NULL;
  const char *output = NULL;
  bool appendOutput = false;

  vect_t *commandList = vect_new();

  for (int i = 0; i < size; i++) {
    const char *curr = vect_get(tokens, i);
    if (strcmp(curr, "<") == 0) {
      if (i + 1 < size) {
        i += 1;
        input = vect_get(tokens, i);
      } else {
        perror("Filename must be after < \n");
      }
    } else if (strcmp(curr, ">>") == 0) {
      if (i + 1 < size) {
        i += 1;
        output = vect_get(tokens, i);
        appendOutput = true;
      } else {
        perror("Filename must be after >> \n");
      }
    } else if (strcmp(curr, ">") == 0) {
      if (i + 1 < size) {
        i += 1;
        output = vect_get(tokens, i);
        appendOutput = false;
      } else {
        perror("Filename must be after > \n");
      }
    } else {
      vect_add(commandList, curr);
    }
  }

  if (vect_size(commandList) == 0) {
    vect_delete(commandList);
    return false;
  }

  const char *command = vect_get(commandList, 0);

  if (strcmp(command, "cd") == 0) { 
    changeDirectory(commandList);
    vect_delete(commandList);
    return false;
  }
  if (strcmp(command, "help") == 0) { 
    shellHelp();
    vect_delete(commandList);
    return false;
  }
  if (strcmp(command, "exit") == 0) { 
    vect_delete(commandList);
    return true;
  }
  if (strcmp(command, "source") == 0) { 
    bool exitBool = sourceCmd(commandList);
    vect_delete(commandList);
    return exitBool;
  }
  if (strcmp(command, "prev") == 0) { 
    vect_delete(commandList);
    if (prevCmd == NULL) {
      perror("No previous command");
      return false;
    }
    printf("%s", prevCmd);
    return sourceLine(prevCmd);
  }

  pid_t pid = fork();

  if (pid == 0 ) {
    if (input != NULL) {
      char *expandedInput = expandVariables(input);
      int fd = open(expandedInput, O_RDONLY);
      dup2(fd, 0);
      close(fd);
      free(expandedInput);
    }
    if (output != NULL) {
      char *expandedOutput = expandVariables(output);
      int flags = O_WRONLY | O_CREAT;
      if (appendOutput) {
        flags |= O_APPEND;
      } else {
        flags |= O_TRUNC;
      }
      int fd = open(expandedOutput, flags, 0644);
      dup2(fd, 1);
      close(fd);
      free(expandedOutput);
    }
    execute(commandList);
    exit(1);
  }

  vect_delete(commandList);
  waitpid(pid, NULL, 0);
  return false;

}

