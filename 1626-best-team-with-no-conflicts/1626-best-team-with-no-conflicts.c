#include <stdlib.h>

typedef struct {
    int age;
    int score;
} Player;
int comparePlayers(const void* a, const void* b) {
    Player* p1 = (Player*)a;
    Player* p2 = (Player*)b;
    if (p1->age != p2->age) {
        return p1->age - p2->age;
    }
    return p1->score - p2->score;
}

int bestTeamScore(int* scores, int scoresSize, int* ages, int agesSize) {
    Player players[scoresSize];
    for (int i = 0; i < scoresSize; i++) {
        players[i].age = ages[i];
        players[i].score = scores[i];
    }
    qsort(players, scoresSize, sizeof(Player), comparePlayers);
    int dp[scoresSize];
    int maxScore = 0;

    for (int i = 0; i < scoresSize; i++) {
        dp[i] = players[i].score;
        for (int j = 0; j < i; j++) {
            if (players[j].score <= players[i].score) {
                if (dp[j] + players[i].score > dp[i]) {
                    dp[i] = dp[j] + players[i].score;
                }
            }
        }
        if (dp[i] > maxScore) {
            maxScore = dp[i];
        }
    }

    return maxScore;
}
