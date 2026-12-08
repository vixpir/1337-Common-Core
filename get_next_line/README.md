*This project has been created as part of the 42 curriculum by lilyass.*

# get_next_line

## Description

**get_next_line** is a C programming project in the 42 Common Core focused on implementing a function that reads and returns a single line at a time from a file descriptor:

```c
char	*get_next_line(int fd);
```

Each successive call returns the next line from `fd`—including the terminating newline character (`\n`), except when reaching end-of-file (EOF) without a trailing `\n`. When nothing remains to be read or an error occurs, the function returns `NULL`.

The core learning objective is mastering **static variables**, dynamic heap memory management, and low-level POSIX `read()` behavior across regular files, standard input (`stdin`), and streams without relying on `libft`, `lseek()`, or global variables.

Both the **mandatory** part (single file descriptor) and the **bonus** part (managing multiple file descriptors simultaneously using a single static variable) are implemented.

### Repository Structure

**File** | **Role**

`get_next_line.h` | Mandatory header, default `BUFFER_SIZE` (`42`), and function prototypes

`get_next_line.c` | Mandatory implementation (`get_next_line` and static pipeline helpers)

`get_next_line_utils.c` | Mandatory string helpers (`ft_strlen`, `ft_strchr`, `ft_strjoin_free`)

`get_next_line_bonus.h` | Bonus header defining `BUFFER_SIZE` (`42`) and `FD_MAX` (`1048576`)

`get_next_line_bonus.c` | Multi-FD implementation using a single static pointer array

`get_next_line_utils_bonus.c` | Bonus string helpers

## Instructions
This project does not include a `Makefile` or a `main.c`; compile the source files directly alongside your own test program using `cc` with `-Wall -Wextra -Werror`.

### Compilation
**Mandatory (with custom `BUFFER_SIZE`):**

Bash

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Mandatory (without `-D BUFFER_SIZE`, uses default `42`):**

```
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Bonus (multiple file descriptors):**

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
    int		fd;
    char	*line;

    fd = open("example.txt", O_RDONLY);
    line = get_next_line(fd);
    while (line != NULL)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

### Execution & Verification
Test across extreme `BUFFER_SIZE` values (`1`, `5`, `42`, `9999`, `10000000`) and check for memory leaks with Valgrind:

```
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

To test reading from standard input (`fd = 0`), call `get_next_line(0)` in `main.c` and run `./gnl` directly from the terminal (press `Ctrl+D` to send EOF) or pipe input into it:

```
printf "first line\nsecond line" | ./gnl
```

## Algorithm & Technical Choices

### Overview: Three-Stage Stash Pipeline
Because `read()` advances the kernel's file offset in fixed chunks of up to `BUFFER_SIZE` bytes—and `lseek()` is forbidden—a single `read()` call often fetches characters past the first `\n`. To avoid losing those extra bytes between calls, the implementation persists unread data in a `static` heap-allocated buffer (`stash`) and processes every call through three static helper functions:

Plaintext

```
get_next_line(fd)
   │
   ├── 1. read_to_stash(fd, stash)   Read chunks of BUFFER_SIZE into stash until '\n' or EOF
   ├── 2. extract_line(stash)        Allocate and return the substring up to and including '\n'
   └── 3. trim_stash(stash)          Save bytes remaining after '\n', free old stash
```

1. **`read_to_stash(int fd, char *stash)`**

Allocates a temporary read buffer of `(size_t)BUFFER_SIZE + 1` bytes on the heap and reads from `fd` in chunks of `BUFFER_SIZE`. Each chunk is null-terminated at `buf[bytes]` (handling short reads at EOF or on `stdin`) and appended to `stash` via `ft_strjoin_free()`, which frees the previous `stash` buffer on every join. The loop stops as soon as a `\n` is found in `stash`, EOF (`bytes == 0`) is reached, or an error (`bytes == -1` or `malloc` failure) occurs—freeing both `buf` and `stash` cleanly on failure.

2. **`extract_line(char *stash)`**

Scans `stash` up to the first `\n` (including it if present) or `\0`, allocates the exact required size (`i + 1`), copies the line, and null-terminates it. If allocation fails, `get_next_line()` frees `stash` and resets `stash = NULL` to prevent dangling pointers on any subsequent call.

3. **`trim_stash(char *stash)`**

Locates the end of the extracted line. If no characters remain after `\n` (or there was no `\n`), it frees `stash` and returns `NULL` so no empty `""` string leaks on the heap. Otherwise, it allocates a new buffer containing only the remaining substring (`stash + i`), frees the old `stash`, and returns the trimmed remainder for the next call.
