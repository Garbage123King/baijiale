#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// 扑克牌的花色和点数面值
const char *suits[] = {"♠", "♥", "♣", "♦"};
const char *ranks[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
// 百家乐对应的点数价值：10, J, Q, K 记为 0
const int values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0};

// 从无限牌靴中抽取一张牌 (0-51)
int draw_card() {
    return rand() % 52;
}

// 打印卡牌
void print_card(int card) {
    int suit = card / 13;
    int rank = card % 13;
    printf("[%s%s] ", suits[suit], ranks[rank]);
}

// 获取单张牌的百家乐点数
int get_value(int card) {
    return values[card % 13];
}

// 核心游戏回合
void play_round(double *balance) {
    int bet_choice;
    double bet_amount;

    printf("\n====================================\n");
    printf(" 当前余额: $%.2f\n", *balance);
    printf("------------------------------------\n");
    printf(" 1. 闲家 (Player) [赔率 1:1]\n");
    printf(" 2. 庄家 (Banker) [赔率 1:0.95]\n");
    printf(" 3. 和局 (Tie)    [赔率 1:8]\n");
    printf(" 0. 离开赌场\n");
    printf("------------------------------------\n");
    printf(" 请选择你的下注目标 (0-3): ");
    
    if (scanf("%d", &bet_choice) != 1 || bet_choice == 0) {
        printf("欢迎下次光临！\n");
        exit(0);
    }

    if (bet_choice < 1 || bet_choice > 3) {
        printf("【!】无效的选择，请重新输入。\n");
        return;
    }

    printf(" 请输入下注金额: $");
    if (scanf("%lf", &bet_amount) != 1 || bet_amount <= 0 || bet_amount > *balance) {
        printf("【!】输入金额无效或余额不足！\n");
        return;
    }

    // 闲家和庄家的手牌
    int p_cards[3], b_cards[3];
    int p_count = 2, b_count = 2;

    // 初始发牌
    p_cards[0] = draw_card(); p_cards[1] = draw_card();
    b_cards[0] = draw_card(); b_cards[1] = draw_card();

    int p_total = (get_value(p_cards[0]) + get_value(p_cards[1])) % 10;
    int b_total = (get_value(b_cards[0]) + get_value(b_cards[1])) % 10;

    printf("\n--- 发牌阶段 ---\n");
    printf("闲家: "); print_card(p_cards[0]); print_card(p_cards[1]); printf(" = %d点\n", p_total);
    printf("庄家: "); print_card(b_cards[0]); print_card(b_cards[1]); printf(" = %d点\n", b_total);

    // 检查天牌 (Natural)
    if (p_total >= 8 || b_total >= 8) {
        printf("\n=> 出现天牌 (Natural)! 双方不再补牌。\n");
    } else {
        printf("\n--- 补牌阶段 ---\n");
        int p_third_card_val = -1; // 记录闲家第三张牌的点数

        // 闲家规则：0-5补牌，6-7停牌
        if (p_total <= 5) {
            p_cards[2] = draw_card();
            p_count = 3;
            p_third_card_val = get_value(p_cards[2]);
            p_total = (p_total + p_third_card_val) % 10;
            printf("闲家补牌: "); print_card(p_cards[2]); printf("-> 闲家总点数: %d点\n", p_total);
        } else {
            printf("闲家停牌 (Stand)。\n");
        }

        // 庄家规则
        int b_draws = 0;
        if (p_count == 2) {
            // 如果闲家停牌，庄家按正常规则：0-5补，6-7停
            if (b_total <= 5) b_draws = 1;
        } else {
            // 如果闲家补牌了，庄家按照复杂的第三张牌规则判断
            if (b_total <= 2) {
                b_draws = 1;
            } else if (b_total == 3 && p_third_card_val != 8) {
                b_draws = 1;
            } else if (b_total == 4 && (p_third_card_val >= 2 && p_third_card_val <= 7)) {
                b_draws = 1;
            } else if (b_total == 5 && (p_third_card_val >= 4 && p_third_card_val <= 7)) {
                b_draws = 1;
            } else if (b_total == 6 && (p_third_card_val == 6 || p_third_card_val == 7)) {
                b_draws = 1;
            }
        }

        if (b_draws) {
            b_cards[2] = draw_card();
            b_count = 3;
            b_total = (b_total + get_value(b_cards[2])) % 10;
            printf("庄家补牌: "); print_card(b_cards[2]); printf("-> 庄家总点数: %d点\n", b_total);
        } else {
            printf("庄家停牌 (Stand)。\n");
        }
    }

    printf("\n--- 结算阶段 ---\n");
    printf("最终比分 -> 闲家: %d点 | 庄家: %d点\n", p_total, b_total);

    int result; // 1: 闲赢, 2: 庄赢, 3: 和局
    if (p_total > b_total) {
        printf(">> 闲家胜 (Player Wins)！\n");
        result = 1;
    } else if (b_total > p_total) {
        printf(">> 庄家胜 (Banker Wins)！\n");
        result = 2;
    } else {
        printf(">> 和局 (Tie)！\n");
        result = 3;
    }

    // 计算奖金
    if (bet_choice == result) {
        if (result == 1) {
            *balance += bet_amount;
            printf("恭喜！你赢得了 $%.2f\n", bet_amount);
        } else if (result == 2) {
            double win_amt = bet_amount * 0.95;
            *balance += win_amt;
            printf("恭喜！你赢得了 $%.2f (扣除5%%佣金)\n", win_amt);
        } else if (result == 3) {
            double win_amt = bet_amount * 8;
            *balance += win_amt;
            printf("恭喜！你赢得了 $%.2f (1赔8)\n", win_amt);
        }
    } else {
        // 如果开出和局，且玩家下注了闲家或庄家，则退回本金 (Push)
        if (result == 3 && (bet_choice == 1 || bet_choice == 2)) {
            printf("和局平手，退回你的下注本金 $%.2f。\n", bet_amount);
        } else {
            *balance -= bet_amount;
            printf("很遗憾，你输掉了 $%.2f\n", bet_amount);
        }
    }
}

int main() {
    // 初始化随机数种子
    srand(time(NULL));
    
    double balance = 1000.0; // 初始本金

    printf("====================================\n");
    printf("        欢迎来到命令行百家乐        \n");
    printf("====================================\n");

    while (balance > 0) {
        play_round(&balance);
    }

    printf("\n你已经破产了！游戏结束。\n");
    return 0;
}
