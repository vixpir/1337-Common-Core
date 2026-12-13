*This project has been created as part of the 42 curriculum by lilyass.*

# get_next_line

## Description

**get_next_line** is a 42 Common Core project that implements a function that reads and returns one line from a file descriptor at a time:

```c
char	*get_next_line(int fd);
```

Each successive call returns the next line from `fd`—including the terminating newline character (`\n`), except when reaching end-of-file (EOF) without a trailing `\n`. When nothing remains to be read or an error occurs, the function returns `NULL`.

This project focuses on:

- static variables and persistent state;
- dynamic memory allocation;
- low-level input with `read()`;
- handling multiple file descriptors in the bonus implementation;
- avoiding `libft`, `lseek()`, and global variables.

Both the mandatory implementation and the bonus implementation are included.

## Repository Structure

| File | Role |
|---|---|
| `get_next_line.h` | Mandatory header and public function/utility prototypes |
| `get_next_line.c` | Mandatory implementation using one static stash |
| `get_next_line_utils.c` | Mandatory string and memory helpers |
| `get_next_line_bonus.h` | Bonus header with `BUFFER_SIZE` and `FD_MAX` |
| `get_next_line_bonus.c` | Bonus implementation with one static stash array |
| `get_next_line_utils_bonus.c` | Bonus string and memory helpers |

## Instructions

This project has no `Makefile` or `main.c`. Compile it together with a test program using `cc` and the project flags:

### Mandatory

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1337 get_next_line.c get_next_line_utils.c main.c -o gnl
```

If `BUFFER_SIZE` is not supplied, it defaults to `42`:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Bonus

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```

## Usage Example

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

## Implementation Overview

A static stash preserves unread bytes that `read()` obtains beyond the first newline.

### Mandatory Part

The mandatory implementation has one static stash:

```c
static char	*stash;
```

Each call follows this pipeline:

```text
get_next_line(fd)
├── read_to_stash(fd, stash)
├── extract_line(stash)
└── trim_stash(stash)
```

1. **`read_to_stash()`**  
   Allocates a temporary buffer of `BUFFER_SIZE + 1` bytes, then reads chunks from `fd`. Every chunk is null-terminated and joined with the existing stash using `ft_strjoin_free()`. Reading stops when a newline is found, EOF is reached, or `read()` fails.

2. **`extract_line()`**  
   Measures and allocates the first line in the stash, including `\n` if present. If allocation fails, the stash is freed and cleared.

3. **`trim_stash()`**  
   Saves the bytes after the extracted newline in a newly allocated string, frees the old stash, and returns the remainder. If no bytes remain, it frees the stash and returns `NULL`.

The mandatory function also rejects a negative file descriptor or a non-positive `BUFFER_SIZE`.

### Bonus Part

The bonus implementation replaces the single stash with a static array indexed by file descriptor:

```c
static char	*stash[FD_MAX];
```

By default, `FD_MAX` is `1048576`. `get_next_line_bonus()` therefore keeps independent unread data for each valid descriptor. It rejects negative descriptors, descriptors outside `[0, FD_MAX)`, and non-positive `BUFFER_SIZE` values.

This allows calls to alternate between multiple open files while preserving each file's position in its own stash:

```c
char *first = get_next_line(fd1);
char *second = get_next_line(fd2);
char *first_next = get_next_line(fd1);
```

## Utility Functions

- `ft_strlen()` returns a C-string length, safely handling `NULL` as length zero.
- `ft_strchr()` searches for a character, including newline detection.
- `ft_strdup()` duplicates a C string.
- `ft_strjoin_free()` joins stash and buffer contents, frees the old stash, and returns the new heap-allocated string.

Every utility and read buffer is heap-allocated only when needed. Returned lines must be freed by the caller.

## Testing

Test with small, default, and large buffer sizes:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=5
-D BUFFER_SIZE=42
-D BUFFER_SIZE=9999
-D BUFFER_SIZE=10000000
```

Test standard input by piping data:

```bash
printf "first line\nsecond line" | ./gnl
```

Check for memory leaks with Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```
