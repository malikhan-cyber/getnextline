*This project has been created as part of the 42 curriculum by alkhan.*

# get_next_line

## Description

`get_next_line` is a C function that reads and returns one line at a time from a file descriptor. Each successive call to `get_next_line()` returns the next line until there is nothing left to read, at which point it returns `NULL`.

The project introduces the concept of **static variables** in C — a variable that retains its value between function calls — which is key to keeping track of leftover buffer data between successive reads.

## Algorithm

The function works in three stages:

1. **Read into a persistent buffer** (`read_until_newline`): Reads chunks of `BUFFER_SIZE` bytes from the file descriptor and appends them to a static buffer, stopping as soon as a newline character (`\n`) is found or EOF is reached.

2. **Extract the line** (`get_newline`): Copies everything up to and including the `\n` from the buffer into a new string, which is returned to the caller.

3. **Update the buffer** (`update_buffer`): After extraction, the remainder of the buffer (anything after the `\n`) is saved back into the static variable, so it is available on the next call without re-reading from the file descriptor.

This approach ensures the function reads **as little as possible** per call, and never discards data already read from the file.

## Files

| File | Description |
|---|---|
| `get_next_line.c` | Core logic: `get_next_line`, `read_until_newline`, `get_newline`, `join_buffer`, `update_buffer` |
| `get_next_line_utils.c` | Helper functions: `ft_strchr`, `ft_strdup`, `ft_strjoin`, `ft_strlen`, `ft_memcpy` |
| `get_next_line.h` | Header file with prototypes and macro definitions |

## Instructions

### Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

The `BUFFER_SIZE` flag is optional. If omitted, the default value defined in the header (`10`) is used. Any positive integer is valid.

### Usage example

```c
int fd = open("file.txt", O_RDONLY);
char *line;

while (1)
{
    line = get_next_line(fd);
    if (!line)
        break;
    printf("%s", line);
    free(line);
}
close(fd);
```

## Resources

- [Static variables in C — GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [read() system call — Linux man page](https://man7.org/linux/man-pages/man2/read.2.html)
- [File descriptors explained](https://www.bottomupcs.com/file_descriptors.xhtml)

### AI usage

Claude (claude.ai) was used as a learning aid during this project — to ask conceptual questions, understanding static variables, finding bugs, asking questions about different ways of writing code. fomatting my README.