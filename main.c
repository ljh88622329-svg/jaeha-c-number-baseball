#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_answer(int ans[3]) {
    int used[10] = {0};
    int idx = 0;
    while (idx < 3) {
        int n = rand() % 9 + 1;
        if (!used[n]) {
            used[n] = 1;
            ans[idx++] = n;
        }
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    int choice = 1;

    while (choice != 0) {
        int ans[3];
        int no_sb_count = 0;
        int win = 0;

        generate_answer(ans);
        printf("\n=== 숫자야구 시작 (1~9 중복 없는 3자리) ===\n");

        while (1) {
            int g[3];
            int strike = 0, ball = 0;

            printf("숫자 3개 입력: ");
            if (scanf("%d %d %d", &g[0], &g[1], &g[2]) != 3) {
                while (getchar() != '\n');
                printf("정수 3개를 다시 입력하세요.\n");
                continue;
            }

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (g[i] == ans[j]) {
                        if (i == j) strike++;
                        else ball++;
                    }
                }
            }

            printf("결과: %d Strike, %d Ball\n", strike, ball);

            if (strike == 3) {
                win = 1;
                break;
            }

            if (strike == 0 && ball == 0) {
                no_sb_count++;
                if (no_sb_count >= 3) {
                    win = 0;
                    break;
                }
            }
        }

        if (win) printf("승리! (3 Strike)\n");
        else printf("패배! (0S 0B 3회 이상) 정답: %d %d %d\n", ans[0], ans[1], ans[2]);

        printf("다시 하려면 1, 종료하려면 0 입력: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 1;
        }
    }

    printf("프로그램을 종료합니다.\n");
    return 0;
}
