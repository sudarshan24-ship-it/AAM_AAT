#include <stdio.h>
#define MAX 105
#define MAXQ 11025
typedef struct {
    int x, y;
} Point;

char* solve(int A, int B, int C, int D,
            int* E, int n5, int* F, int n6) {
    int blocked[MAX][MAX] = {0};
    int visited[MAX][MAX] = {0};
    int dx[8] = {-1,-1,-1,0,0,1,1,1};
    int dy[8] = {-1,0,1,-1,1,-1,0,1};

    int i, j, k, d;
    int nx, ny;
    Point q[MAXQ];
    int front = 0, rear = 0;
    // Mark blocked cells
    for (i = 0; i <= A; i++) {
        for (j = 0; j <= B; j++) {
            for (k = 0; k < C; k++) {

                long long px = i - E[k];
                long long py = j - F[k];

                if (px*px + py*py <= 1LL*D*D) {
                    blocked[i][j] = 1;
                    break;
                }
            }
        }
    }
    if (blocked[0][0] || blocked[A][B])
        return "NO";
    // BFS
    q[rear].x = 0;
    q[rear].y = 0;
    rear++;
    visited[0][0] = 1;
    while (front < rear) {
        Point curr = q[front++];
        if (curr.x == A && curr.y == B)
            return "YES";
        for (d = 0; d < 8; d++) {
            nx = curr.x + dx[d];
            ny = curr.y + dy[d];
            if (nx >= 0 && nx <= A &&
                ny >= 0 && ny <= B &&
                !blocked[nx][ny] &&
                !visited[nx][ny]) {
                visited[nx][ny] = 1;
                q[rear].x = nx;
                q[rear].y = ny;
                rear++;
            }
        }
    }
    return "NO";
}
