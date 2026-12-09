Using the tokens library
========================

This is a simple tokenizing library. The function `tokenize` takes a NULL-terminated character buffer (i.e., a string) and splits it into shell tokens, returning a vector containing the individual tokens. It uses a vector implementation (see `vect.h` for the API details).

To use the tokenizer, copy (or unzip) the files `libtokens.a`, `tokens.h` and `vect.h` to the destination directory (e.g., alongside your shell.c). You'll want to include both `tokens.h` and `vect.h` in the appropriate C file. See `tokenize.c` for a simple example. The program can be compiles by using:


    gcc -o tokenize tokenize.c -L. -ltokens


To use it in your shell project, update the Makefile, replacing the lines

    shell: $(SHELL_OBJS)
    	$(CC) $(CFLAGS) -o $@ $^

with

    shell: $(SHELL_OBJS) libtokens.a
    	$(CC) $(CFLAGS) -o $@ $^ -L. -ltokens
