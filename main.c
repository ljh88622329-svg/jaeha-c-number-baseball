/*
 * [출처 및 저작권 안내]
 * - 기본 숫자야구 게임 규칙 및 C 표준 입출력/난수 처리 개념을 참고하여 작성함.
 * - 코드 작성 및 디버깅 과정에서 AI 도구 및 웹 자료의 도움을 받음.
 *
 * [본인이 수정·보완한 사항]
 * 1. 입력 예외 처리(is_valid_guess 및 scanf 입력 버퍼 정리): 1~9 범위 밖 숫자,
 *    중복 숫자, 비정수 입력을 걸러내고 재입력을 받도록 보완함.
 * 2. 패배 조건 추가: 0 Strike 0 Ball이 3회 누적되면 해당 라운드를 패배로 처리함.
 * 3. 게임 진행 및 전적 관리 추가: 회차 표시([N회차]), 누적 승/패 전적 출력,
 *    재시작/종료 선택 루프를 구현함.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 1부터 9까지 중복 없는 난수 3개를 생성해 정답 배열에 저장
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

// 입력값 유효성 검사 (1~9 범위 및 중복 여부 확인)
int is_valid_guess(int g[3]) {
    for (int i = 0; i < 3; i++) {
        if (g[i] < 1 || g[i] > 9) {
            printf("1부터 9 사이의 숫자만 입력하세요.\n");
            return 0;
        }
        for (int j = i + 1; j < 3; j++) {
            if (g[i] == g[j]) {
                printf("중복되지 않는 숫자 3개를 입력하세요.\n");
                return 0;
            }
        }
    }
    return 1;
}

int main(void) {
    srand((unsigned int)time(NULL));
    int choice = 1;
    int win_cnt = 0, lose_cnt = 0;

    while (choice != 0) {
        int ans[3];
        int no_sb_count = 0; // 0 Strike, 0 Ball 누적 횟수
        int try_count = 0;   // 유효한 입력 기준 회차
        int win = 0;

        generate_answer(ans);
        printf("\n=== 숫자야구 시작 (1~9 중복 없는 3자리) ===\n");

        while (1) {
            int g[3];
            int strike = 0, ball = 0;

            printf("[%d회차] 숫자 3개 입력: ", try_count + 1);
            if (scanf("%d %d %d", &g[0], &g[1], &g[2]) != 3) {
                while (getchar() != '\n');
                printf("정수 3개를 다시 입력하세요.\n");
                continue;
            }

            if (!is_valid_guess(g)) {
                continue;
            }

            try_count++;

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (g[i] == ans[j]) {
                        if (i == j) strike++;
                        else ball++;
                    }
                }
            }

            if (strike == 0 && ball == 0) {
                no_sb_count++;
                printf("결과: 0 Strike, 0 Ball (노스트라이크·노볼 %d/3회)\n", no_sb_count);
            } else {
                printf("결과: %d Strike, %d Ball\n", strike, ball);
            }

            if (strike == 3) {
                win = 1;
                win_cnt++;
                break;
            }

            if (no_sb_count >= 3) {
                win = 0;
                lose_cnt++;
                break;
            }
        }

        if (win) {
            printf("승리! (%d회 만에 3 Strike)\n", try_count);
        } else {
            printf("패배! (0S 0B 3회 누적) 정답: %d %d %d\n", ans[0], ans[1], ans[2]);
        }

        printf("현재 전적 - %d승 %d패\n", win_cnt, lose_cnt);
        printf("다시 하려면 1, 종료하려면 0 입력: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 1;
        }
    }

    printf("최종 전적 - %d승 %d패. 프로그램을 종료합니다.\n", win_cnt, lose_cnt);
    return 0;
}
오른쪽 위 Commit changes... 버튼을 누르고, 커밋 메시지에
