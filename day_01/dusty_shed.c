#include <stdint.h>
#include <stdio.h>

int main(void) {
    uint16_t count[1000] = {0};
    uint16_t top[4] = {0};
    int id, read;

    while ((read = scanf("%d", &id)) == 1) {
        if (id < 1 || id >= 1000 || count[id] == UINT16_MAX) return 1;
        if (++count[id] <= count[top[3]] && id != top[3]) continue;

        // Find this ID in the top four, or enter at fourth place.
        int pos = 0;
        while (pos < 3 && top[pos] != id) ++pos;
        while (pos > 0 && count[id] > count[top[pos - 1]]) {
            top[pos] = top[pos - 1];
            --pos;
        }
        top[pos] = (uint16_t)id;
    }

    if (read != EOF || ferror(stdin) || top[2] == 0) return 1;
    if (count[top[2]] == count[top[3]]) {
        fputs("Tie for third place\n", stderr);
        return 1;
    }
    printf("%lu\n", (unsigned long)top[0] * top[1] * top[2]);
}
