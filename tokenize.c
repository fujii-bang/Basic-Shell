#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "tokens-Linux-x86_64/tokens.h"
#include "tokens-Linux-x86_64/vect.h"

#define BUFFER_SIZE 1024

vect_t *tokenize(const char *input) {
  if (input == NULL) return NULL;
  
  vect_t *tokens = vect_new();
  if (tokens == NULL) return NULL;
  
  char buffer[BUFFER_SIZE];
  size_t bufferLen = 0;
  int inQuotes = 0; // 0 = not quoted, 1 = single quote, 2 = double quote
  
  for (size_t i = 0; input[i] != '\0'; i++) {
    char c = input[i];
    
    // Handle quotes
    if (c == '\'' && inQuotes != 2) {
      if (inQuotes == 1) {
        inQuotes = 0;
      } else if (inQuotes == 0) {
        inQuotes = 1;
      } else {
        buffer[bufferLen++] = c;
      }
      continue;
    }
    
    if (c == '"' && inQuotes != 1) {
      if (inQuotes == 2) {
        inQuotes = 0;
      } else if (inQuotes == 0) {
        inQuotes = 2;
      } else {
        buffer[bufferLen++] = c;
      }
      continue;
    }
    
    // Handle whitespace outside quotes
    if ((c == ' ' || c == '\t' || c == '\n' || c == '\r') && inQuotes == 0) {
      if (bufferLen > 0) {
        buffer[bufferLen] = '\0';
        vect_add(tokens, buffer);
        bufferLen = 0;
      }
      continue;
    }
    
    // Handle special characters outside quotes
    if (inQuotes == 0) {
      if (c == ';' || c == '|' || c == '(' || c == ')' || 
          c == '<' || c == '>') {
        
        // Handle >> and &&  and || operators
        if (c == '>' && i + 1 < strlen(input) && input[i + 1] == '>') {
          if (bufferLen > 0) {
            buffer[bufferLen] = '\0';
            vect_add(tokens, buffer);
            bufferLen = 0;
          }
          vect_add(tokens, ">>");
          i++;
          continue;
        }
        
        if (c == '&' && i + 1 < strlen(input) && input[i + 1] == '&') {
          if (bufferLen > 0) {
            buffer[bufferLen] = '\0';
            vect_add(tokens, buffer);
            bufferLen = 0;
          }
          vect_add(tokens, "&&");
          i++;
          continue;
        }
        
        if (c == '|' && i + 1 < strlen(input) && input[i + 1] == '|') {
          if (bufferLen > 0) {
            buffer[bufferLen] = '\0';
            vect_add(tokens, buffer);
            bufferLen = 0;
          }
          vect_add(tokens, "||");
          i++;
          continue;
        }
        
        if (bufferLen > 0) {
          buffer[bufferLen] = '\0';
          vect_add(tokens, buffer);
          bufferLen = 0;
        }
        
        if (c == '&') {
          vect_add(tokens, "&");
        } else {
          char opStr[2] = {c, '\0'};
          vect_add(tokens, opStr);
        }
        continue;
      }
    }
    
    // Regular character
    if (bufferLen < BUFFER_SIZE - 1) {
      buffer[bufferLen++] = c;
    }
  }
  
  // Add last token if any
  if (bufferLen > 0) {
    buffer[bufferLen] = '\0';
    vect_add(tokens, buffer);
  }
  
  return tokens;
}
