#include <stdint.h>
#include <stdio.h>

static void keep_four(const uint16_t count[], uint16_t leaders[4], uint16_t id, int least) {
    uint16_t frequency = count[id];
    int pos = 3;
    for (; pos >= 0; --pos) {
        uint16_t other = leaders[pos];
        if (other && (least ? frequency >= count[other] : frequency <= count[other])) break;
        if (pos < 3) leaders[pos + 1] = other;
    }
    if (pos < 3) leaders[pos + 1] = id;
}

int main(void) {
    uint16_t count[1000] = {0};
    uint16_t top[4] = {0}, bottom[4] = {0};
    int id, read;

    while ((read = scanf("%d", &id)) == 1) {
        if (id < 1 || id >= 1000 || count[id] == UINT16_MAX) return 1;
        ++count[id];
    }
    if (read != EOF || ferror(stdin)) return 1;

    for (uint16_t candidate = 1; candidate < 1000; ++candidate) {
        if (!count[candidate]) continue;
        keep_four(count, top, candidate, 0);
        keep_four(count, bottom, candidate, 1);
    }

    if (!top[2]) return 1;
    if (count[top[2]] == count[top[3]] || count[bottom[2]] == count[bottom[3]]) {
        fputs("Tie for third place\n", stderr);
        return 1;
    }
    printf("%lu\n%lu\n", (unsigned long)top[0] * top[1] * top[2],
                          (unsigned long)bottom[0] * bottom[1] * bottom[2]);
}
