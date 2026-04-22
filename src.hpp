#ifndef SRC_HPP_INCLUDED
#define SRC_HPP_INCLUDED

// Helper: check if character ch is in the delimiter string
inline bool __oj_is_delim(char ch, const char *delim) {
    for (const char *p = delim; *p != '\0'; ++p) {
        if (*p == ch) return true;
    }
    return false;
}

// strtok implementation with internal static state; no standard library usage
inline char *strtok(char * __restrict str, const char * __restrict delim) {
    static char *save = 0; // internal state across calls

    char *p = (str != 0) ? str : save;
    if (p == 0) return 0;

    // Skip leading delimiters
    while (*p != '\0' && __oj_is_delim(*p, delim)) {
        ++p;
    }

    if (*p == '\0') {
        save = 0;      // no more tokens
        return 0;
    }

    char *token_start = p;

    // Advance until next delimiter or end
    while (*p != '\0' && !__oj_is_delim(*p, delim)) {
        ++p;
    }

    if (*p == '\0') {
        save = 0;      // no further tokens
        return token_start;
    } else {
        *p = '\0';    // terminate current token
        save = p + 1;  // save position for next call
        return token_start;
    }
}

#endif // SRC_HPP_INCLUDED
