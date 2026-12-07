*This project has been created as part of the 42 curriculum by irebah.*

# Get Next Line

## Description

Get Next Line (GNL) is a C programming project that consists of implementing a function capable of reading a file descriptor line by line.

The function returns one line per call, allowing a program to read a file progressively without loading its entire contents into memory.

A returned line includes the newline character (`\n`) when one is present. If the end of the file is reached and some content remains without a final newline, that remaining content is returned as the last line.

This project focuses on understanding file descriptors, the `read()` system call, static variables, pointers, dynamic memory allocation, and memory management.

### Project Goals

- Read files line by line using a file descriptor.
- Understand how `read()` retrieves data from a file.
- Preserve unread data between successive function calls.
- Handle different `BUFFER_SIZE` values.
- Manage dynamically allocated memory correctly.
- Handle end-of-file (EOF) and reading errors.
- Support multiple file descriptors in the Bonus part.

## Algorithm

The implementation is based on a persistent storage mechanism combined with dynamic memory allocation.

Two main memory areas are used:

- **Buffer:** Temporarily stores the bytes returned by `read()`.
- **Store:** Accumulates the data read from the file and preserves any remaining content between function calls.

### Algorithm Steps

1. **Initialize the Store**

   A static pointer is used to preserve the Store between calls. If it has not been initialized, an empty string is allocated.

2. **Allocate the Buffer**

   A buffer of `BUFFER_SIZE + 1` bytes is allocated. The additional byte is reserved for the null terminator (`\0`).

3. **Read Data**

   The `read()` function retrieves up to `BUFFER_SIZE` bytes from the specified file descriptor.

4. **Append Data to the Store**

   The newly read data is concatenated with the existing Store. A new memory allocation is created to hold the combined content.

5. **Search for a Newline**

   The Store is checked for the newline character (`\n`). If no newline is found, another read operation is performed.

6. **Extract the Line**

   Once a newline is found, the first line is extracted and returned to the caller.

7. **Preserve Remaining Content**

   The content following the returned line is stored for the next function call.

8. **Handle EOF and Errors**

   If EOF is reached, any remaining content is returned. If no content remains, or a reading error occurs, the function returns `NULL`.

### Algorithm Justification

The `read()` function reads a specified number of bytes, not necessarily a complete line. Therefore, a single read operation may return only part of a line or several lines at once.

To handle this behavior, the implementation uses a persistent Store that accumulates data until a newline is found or EOF is reached.

Dynamic memory allocation allows the Store to grow according to the amount of data read, without requiring a fixed maximum line length.

A static pointer preserves the unread content between calls, making it possible to return one line at a time without losing data.

This approach separates temporary reading operations from persistent data storage and ensures that the function can handle different line lengths and buffer sizes.

## Instructions

### Compilation

The `BUFFER_SIZE` can be defined at compilation time using the `-D` compiler option.

**Mandatory:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
main.c get_next_line.c get_next_line_utils.c -o gnl
```

**Bonus:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl
```

The value of `BUFFER_SIZE` can be changed to test different reading sizes.

### Usage

Include the appropriate header in your C program:

```c
#include "get_next_line.h"
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
```

Example:

```c
int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
```

### Return Values

`get_next_line()` returns:

- A dynamically allocated string containing the next line.
- The remaining content when EOF is reached, even if it does not end with `\n`.
- `NULL` when EOF is reached and no content remains, or when an error occurs.

**Important:** The caller is responsible for freeing every returned line.

## Mandatory and Bonus

### Mandatory

The Mandatory implementation uses a single static pointer:

```c
static char *store;
```

It preserves the reading state between function calls and handles one file descriptor at a time.

### Bonus

The Bonus implementation supports multiple file descriptors simultaneously by maintaining an independent Store for each descriptor.

It uses an array of static pointers:

```c
static char *store[1024];
```

Each file descriptor has its own storage, preventing data from different files from being mixed.

The implementation accepts file descriptor indexes from `0` to `1023`.

## Testing

The implementation should be tested with different scenarios:

- Empty files.
- Files containing a single line.
- Files containing multiple lines.
- Files without a final newline.
- Very long lines.
- Different `BUFFER_SIZE` values, such as `1`, `2`, `42`, and `100`.
- Multiple file descriptors simultaneously (Bonus).
- Invalid file descriptors.
- Reading errors.
- Memory allocation failures.
- Memory leaks and invalid memory accesses.

## Resources

### Documentation

- [read() — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [open() — Linux Manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [close() — Linux Manual](https://man7.org/linux/man-pages/man2/close.2.html)
- [malloc() — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [free() — Linux Manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [The C Programming Language — Kernighan and Ritchie](https://en.wikipedia.org/wiki/The_C_Programming_Language)

### AI Usage

AI assistance was used during the development process for:

- Explaining C programming concepts related to the project.
- Understanding file descriptors and the `read()` system call.
- Understanding Stack, Heap, pointers, and static variables.
- Analyzing memory allocation and deallocation.
- Understanding EOF, reading errors, and edge cases.
- Reviewing the algorithm and helping organize this documentation.

AI was used as a learning and documentation support tool, not as a replacement for understanding the implementation.

---

**Project:** Get Next Line  
**Language:** C  
**Curriculum:** 42 / 1337