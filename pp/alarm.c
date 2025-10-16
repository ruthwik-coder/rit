// this works good only in wsl

#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <unistd.h>

#define HEIGHT 5

static const char *DIGIT[10][HEIGHT] = {
    { "███", "█ █", "█ █", "█ █", "███" }, // 0
    { "  █", "  █", "  █", "  █", "  █" }, // 1
    { "███", "  █", "███", "█  ", "███" }, // 2
    { "███", "  █", "███", "  █", "███" }, // 3
    { "█ █", "█ █", "███", "  █", "  █" }, // 4
    { "███", "█  ", "███", "  █", "███" }, // 5
    { "███", "█  ", "███", "█ █", "███" }, // 6
    { "███", "  █", "  █", "  █", "  █" }, // 7
    { "███", "█ █", "███", "█ █", "███" }, // 8
    { "███", "█ █", "███", "  █", "███" }  // 9
};

static const char *COLON[HEIGHT] = { "   ", " █ ", "   ", " █ ", "   " };

static void print_big_str(const char *s) {
    size_t n = strlen(s);
    for (int row = 0; row < HEIGHT; ++row) {
        for (size_t i = 0; i < n; ++i) {
            char c = s[i];
            if (c >= '0' && c <= '9') {
                fputs(DIGIT[c - '0'][row], stdout);
            } else if (c == ':') {
                fputs(COLON[row], stdout);
            } else if (c == ' ') {
                fputs("   ", stdout);
            } else {
                fputs("???", stdout);
            }
            if (i + 1 < n) fputs("  ", stdout);
        }
        putchar('\n');
    }
}

static int parse_time(const char *str) {
    int h = 0, m = 0, s = 0;
    if (sscanf(str, "%d:%d:%d", &h, &m, &s) == 3) {
        return h * 3600 + m * 60 + s;
    } else if (sscanf(str, "%d:%d", &m, &s) == 2) {
        return m * 60 + s;
    } else if (sscanf(str, "%d", &s) == 1) {
        return s;
    }
    return -1;
}

static void format_time(int total_seconds, char *buf, size_t size) {
    int h = total_seconds / 3600;
    int m = (total_seconds % 3600) / 60;
    int s = total_seconds % 60;
    if (h > 0)
        snprintf(buf, size, "%d:%02d:%02d", h, m, s);
    else
        snprintf(buf, size, "%d:%02d", m, s);
}

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "");

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <start_time> <alarm_duration>\n", argv[0]);
        fprintf(stderr, "Time format: HH:MM:SS or MM:SS or SS\n");
        return 1;
    }
printf("\n \n");
    int start_seconds = parse_time(argv[1]);
    int alarm_seconds = parse_time(argv[2]);

    if (start_seconds < 0 || alarm_seconds < 0) {
        fprintf(stderr, "Invalid time format.\n");
        return 1;
    }

    while (start_seconds > 0) {
        char buf[16];
        format_time(start_seconds, buf, sizeof(buf));

        printf("\033[%dA\033[J", HEIGHT); // clear timer area
        print_big_str(buf);
        fflush(stdout);

        sleep(1);
        start_seconds--;
    }

    // Show 0:00 and start alarm loop
    printf("\033[%dA\033[J", HEIGHT);
    print_big_str("0:00");

    for (int i = 0; i < alarm_seconds; i++) {
        printf("\a");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}

