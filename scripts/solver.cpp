#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define MAX_N 32

int n;
int seq[MAX_N];
int vis[MAX_N];
int low[MAX_N];
uint64_t total_count = 0;

// Returns: 0 if reverse(seq) < seq (prune), 1 if palindrome, 2 if seq < reverse(seq)
static inline int symmetry_weight(void) {
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        if (seq[i] < seq[j]) return 2;
        if (seq[i] > seq[j]) return 0;
    }
    return 1;
}

void backtrack(int idx) {
    if (idx == n) {
        total_count += symmetry_weight();
        return;
    }
    int rem = n - 1 - idx;
    int hi = n - 1;

    // Enforce seq[0] <= seq[n - 1] early
    if (idx == n - 1 && low[idx] < seq[0]) {
        low[idx] = seq[0];
    }

    for (int val = low[idx]; val <= hi; val++) {
        seq[idx] = val;
        int visible_left[MAX_N];
        int v_cnt = 0;
        int best_dy = -1000000;
        int best_dx = 1;
        int possible = 1;

        for (int k = idx - 1; k >= 0; k--) {
            int dy = seq[k] - val;
            int dx = idx - k;
            int is_vis = 0;
            if (k == idx - 1 || dy * best_dx >= best_dy * dx) {
                visible_left[v_cnt++] = k;
                best_dy = dy;
                best_dx = dx;
                is_vis = 1;
            }
            int new_v = vis[k] + is_vis;
            if (new_v > seq[k] || new_v + rem < seq[k]) {
                possible = 0;
                break;
            }
        }
        if (!possible) continue;
        if (v_cnt > val || v_cnt + rem < val) continue;

        vis[idx] = v_cnt;
        for (int i = 0; i < v_cnt; i++) vis[visible_left[i]]++;

        backtrack(idx + 1);

        for (int i = 0; i < v_cnt; i++) vis[visible_left[i]]--;
        vis[idx] = 0;
    }
    if (idx == n - 1) low[idx] = 1; // restore for backtracking
}

uint64_t solve(int target_n) {
    if (target_n == 1) return 1;
    n = target_n;
    total_count = 0;
    for (int i = 0; i < n; i++) {
        seq[i] = 0;
        vis[i] = 0;
        low[i] = (i == 0 || i == n - 1) ? 1 : 2;
    }
    backtrack(0);
    return total_count;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <n> | <start_n> <end_n>\n", argv[0]);
        return 1;
    }

    int start_n = atoi(argv[1]);
    int end_n = (argc == 3) ? atoi(argv[2]) : start_n;

    if (start_n < 1 || end_n >= MAX_N || start_n > end_n) {
        fprintf(stderr, "Error: require 1 <= start_n <= end_n < %d\n", MAX_N);
        return 1;
    }

    for (int target_n = start_n; target_n <= end_n; target_n++) {
        clock_t start = clock();
        uint64_t ans = solve(target_n);
        double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;

        printf("n = %2d: %llu (%.3fs)\n", target_n, (unsigned long long)ans, elapsed);
        fflush(stdout);
    }
    return 0;
}
