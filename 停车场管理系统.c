/* ====================
停车场车辆管理系统
学号16题目：车牌号、车位号、入场时间、车型、停车费
数据文件：data.txt
=================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200
#define FILE_NAME "data.txt"

/* ---------- 1. 数据结构 ---------- */
typedef struct {
    char plate[20];      /* 车牌号，唯一，用于查找 */
    char space[20];      /* 车位号 */
    char enterTime[30];  /* 入场时间，建议不要含空格，如 2026-12-31_08:30 */
    char carType[20];    /* 车型 */
    float fee;           /* 停车费 */
} Record;

Record list[MAX];
int total = 0;

/* ---------- 2. 函数声明 ---------- */
void loadData(void);
void saveData(void);
void showMenu(void);
void addRecord(void);
void delRecord(void);
void modRecord(void);
void findRecord(void);
void showAll(void);
int findIndex(const char *plate);
void clearInput(void);
void pauseScreen(void);

/* ---------- 3. 主函数 ---------- */
int main(void)
{
    int choice;

    /* Windows控制台中文乱码时可取消下面一行注释 */
    //system("chcp 65001"); 

    loadData();

    while (1) {
        showMenu();
        printf("请输入功能编号：");
        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("输入非法，请输入数字！\n");
            pauseScreen();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: addRecord(); break;
            case 2: delRecord(); break;
            case 3: modRecord(); break;
            case 4: findRecord(); break;
            case 5: showAll(); break;
            case 0:
                saveData();
                printf("数据已保存，感谢使用，再见！\n");
                return 0;
            default:
                printf("无此功能，请重新选择！\n");
        }
        pauseScreen();
    }
    return 0;
}

/* ---------- 4. 菜单 ---------- */
void showMenu(void)
{
    printf("\n==================\n");
    printf("   停车场车辆管理系统（主菜单）\n");
    printf("==================\n");
    printf(" 1. 增加记录      2. 删除记录\n");
    printf(" 3. 修改记录      4. 查询记录\n");
    printf(" 5. 显示全部      0. 保存并退出\n");
    printf("-------------------\n");
    printf(" 当前记录数：%d / %d\n", total, MAX);
    printf("==================\n");
}

/* ---------- 5. 按车牌号查找下标 ---------- */
int findIndex(const char *plate)
{
    int i;
    for (i = 0; i < total; i++) {
        if (strcmp(list[i].plate, plate) == 0)
            return i;
    }
    return -1;
}

/* ---------- 6. 增 ---------- */
void addRecord(void)
{
    char plate[20];

    if (total >= MAX) {
        printf("记录已满，无法继续添加！\n");
        return;
    }

    printf("\n--- 新增车辆记录 ---\n");
    printf("请输入车牌号：");
    scanf("%19s", plate);
    clearInput();

    if (findIndex(plate) != -1) {
        printf("该车牌号已存在，不允许重复！\n");
        return;
    }

    strcpy(list[total].plate, plate);

    printf("请输入车位号：");
    scanf("%19s", list[total].space);

    printf("请输入入场时间（不要含空格，如2026-12-31_08:30）：");
    scanf("%29s", list[total].enterTime);

    printf("请输入车型：");
    scanf("%19s", list[total].carType);

    printf("请输入停车费：");
    while (scanf("%f", &list[total].fee) != 1) {
        clearInput();
        printf("停车费格式错误，请重新输入：");
    }
    clearInput();

    total++;
    saveData();
    printf("添加成功，当前共 %d 条记录。\n", total);
}

/* ---------- 7. 删 ---------- */
void delRecord(void)
{
    char plate[20];
    int idx, i;

    printf("\n--- 删除车辆记录 ---\n");
    if (total == 0) {
        printf("暂无记录可删除！\n");
        return;
    }

    printf("请输入要删除的车牌号：");
    scanf("%19s", plate);
    clearInput();

    idx = findIndex(plate);
    if (idx == -1) {
        printf("未找到车牌号为 %s 的记录！\n", plate);
        return;
    }

    for (i = idx; i < total - 1; i++) {
        list[i] = list[i + 1];
    }
    total--;
    saveData();
    printf("删除成功，剩余 %d 条记录。\n", total);
}

/* ---------- 8. 改 ---------- */
void modRecord(void)
{
    char plate[20];
    int idx;
    char buf[64];

    printf("\n--- 修改车辆记录 ---\n");
    if (total == 0) {
        printf("暂无记录可修改！\n");
        return;
    }

    printf("请输入要修改的车牌号：");
    scanf("%19s", plate);
    clearInput();

    idx = findIndex(plate);
    if (idx == -1) {
        printf("未找到车牌号为 %s 的记录！\n", plate);
        return;
    }

    printf("原记录：%s %s %s %s %.2f\n",
           list[idx].plate, list[idx].space,
           list[idx].enterTime, list[idx].carType,
           list[idx].fee);

    printf("请输入新车位号（直接回车表示不改）：");
    if (fgets(buf, sizeof(buf), stdin) != NULL && buf[0] != '\n')
        sscanf(buf, "%19s", list[idx].space);

    printf("请输入新入场时间（直接回车表示不改）：");
    if (fgets(buf, sizeof(buf), stdin) != NULL && buf[0] != '\n')
        sscanf(buf, "%29s", list[idx].enterTime);

    printf("请输入新车型（直接回车表示不改）：");
    if (fgets(buf, sizeof(buf), stdin) != NULL && buf[0] != '\n')
        sscanf(buf, "%19s", list[idx].carType);

    printf("请输入新停车费（输入 -1 表示不改）：");
    {
        float f;
        if (scanf("%f", &f) == 1 && f != -1.0f)
            list[idx].fee = f;
        clearInput();
    }

    saveData();
    printf("修改完成！\n");
}

/* ---------- 9. 查 ---------- */
void findRecord(void)
{
    char plate[20];
    int idx;

    printf("\n--- 查询车辆记录 ---\n");
    if (total == 0) {
        printf("暂无记录可查询！\n");
        return;
    }

    printf("请输入要查询的车牌号：");
    scanf("%19s", plate);
    clearInput();

    idx = findIndex(plate);
    if (idx == -1) {
        printf("未找到车牌号为 %s 的记录！\n", plate);
        return;
    }

    printf("\n车牌号\t车位号\t入场时间\t\t车型\t停车费\n");
    printf("%s\t%s\t%s\t%s\t%.2f\n",
           list[idx].plate, list[idx].space,
           list[idx].enterTime, list[idx].carType,
           list[idx].fee);
}

/* ---------- 10. 显示全部 ---------- */
void showAll(void)
{
    int i;

    printf("\n--- 全部车辆记录 ---\n");
    if (total == 0) {
        printf("暂无任何记录！\n");
        return;
    }

    printf("车牌号\t车位号\t入场时间\t\t车型\t停车费\n");
    for (i = 0; i < total; i++) {
        printf("%s\t%s\t%s\t%s\t%.2f\n",
               list[i].plate, list[i].space,
               list[i].enterTime, list[i].carType,
               list[i].fee);
    }
    printf("共 %d 条记录。\n", total);
}

/* ---------- 11. 文件读写 ---------- */
void loadData(void)
{
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
        return;

    total = 0;
    while (total < MAX &&
           fscanf(fp, "%19s %19s %29s %19s %f",
                  list[total].plate,
                  list[total].space,
                  list[total].enterTime,
                  list[total].carType,
                  &list[total].fee) == 5) {
        total++;
    }
    fclose(fp);
    printf("已载入历史记录 %d 条。\n", total);
}

void saveData(void)
{
    FILE *fp = fopen(FILE_NAME, "w");
    int i;

    if (fp == NULL) {
        printf("警告：数据文件写入失败！\n");
        return;
    }

    for (i = 0; i < total; i++) {
        fprintf(fp, "%s %s %s %s %.2f\n",
                list[i].plate,
                list[i].space,
                list[i].enterTime,
                list[i].carType,
                list[i].fee);
    }
    fclose(fp);
}

/* ---------- 12. 辅助函数 ---------- */
void clearInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void pauseScreen(void)
{
    printf("\n按回车键继续...");
    getchar();
}
