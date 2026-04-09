# _printf Flowchart

This flowchart shows the main execution path of `_printf`.

## Main Logic

```mermaid
flowchart TD
    A[Start _printf(format, ...)] --> B{format == NULL?}
    B -- Yes --> C[Return -1]
    B -- No --> D[va_start(args, format)]
    D --> E[Set count = 0 and i = 0]
    E --> F{format[i] == '\\0'?}
    F -- Yes --> G[va_end(args)]
    G --> H[Return count]
    F -- No --> I{format[i] != '%'?}
    I -- Yes --> J[write current character]
    J --> K[count += 1]
    K --> L[i++]
    L --> F
    I -- No --> M[i++ to inspect specifier]
    M --> N{format[i] == '\\0'?}
    N -- Yes --> O[va_end(args)]
    O --> P[Return -1]
    N -- No --> Q{Specifier?}
    Q -- c --> R[print_char(args)]
    Q -- s --> S[print_string(args)]
    Q -- d or i --> T[print_int(args)]
    Q -- % --> U[print_percent()]
    Q -- other --> V[write '%' and unknown specifier]
    R --> W[Add printed length to count]
    S --> W
    T --> W
    U --> W
    V --> W
    W --> L
```

## How to Present It

1. `_printf` first checks whether `format` is `NULL`.
2. If `format` is valid, it initializes the variadic argument list.
3. It reads the format string one character at a time.
4. Normal characters are written directly to standard output.
5. When `%` is found, the next character is interpreted as a specifier.
6. According to the specifier, `_printf` prints a character, string, integer, or `%`.
7. Each printed element increases the `count`.
8. At the end, `_printf` returns the total number of printed characters.

## Supported Specifiers In This Version

- `%c`
- `%s`
- `%d`
- `%i`
- `%%`
