#include <stdio.h>
#include <stdlib.h>
typedef struct {
    long long a, b, p;
} Project;
int cmp(const void *x, const void *y) {
    Project *p = (Project *)x;
    Project *q = (Project *)y;
    if (p->b < q->b) return -1;
    if (p->b > q->b) return 1;
    return 0;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    Project p[n];
    for (int i = 0; i < n; i++) {
        if (scanf("%lld %lld %lld",
                  &p[i].a, &p[i].b, &p[i].p) != 3)
            return 0;
    }
    qsort(p, n, sizeof(Project), cmp);
    long long dp[n + 1];
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        int low = 0, high = i;
        while (low < high) {
            int mid = (low + high) / 2;
            if (p[mid].b < p[i].a)
                low = mid + 1;
            else
                high = mid;
        }
        long long take = p[i].p + dp[low];
        long long skip = dp[i];
        dp[i + 1] = (take > skip) ? take : skip;
    }
    printf("%lld\n", dp[n]);
    return 0;
}
/*#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long start, end, reward;
} Project;

int compare(const void *a, const void *b) {
    Project *p = (Project *)a;
    Project *q = (Project *)b;
    if (p->end < q->end) return -1;
    if (p->end > q->end) return 1;
    return 0;
}

// Find the last compatible project
int findCompatible(Project p[], int i, long long start) {
    int low = 0, high = i - 1;
    int ans = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (p[mid].end < start) {
            ans = mid + 1;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1)
        return 1;
    Project p[n];
    for (int i = 0; i < n; i++) {
        if (scanf("%lld %lld %lld",
                  &p[i].start,
                  &p[i].end,
                  &p[i].reward) != 3)
            return 1;
    }
    // Sort projects by ending day
    qsort(p, n, sizeof(Project), compare);
    long long dp[n + 1];
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        int j = findCompatible(p, i, p[i].start);

        long long take = p[i].reward + dp[j];
        long long skip = dp[i];

        dp[i + 1] = (take > skip) ? take : skip;
    }
    printf("%lld\n", dp[n]);

    return 0;
}
*/

