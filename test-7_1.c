#include <stdio.h>
struct Student {
    int id;
    int score;
};
void sortStudents(struct Student students[], int count);
int main() {
    struct Student students[50];
    int count = 0;
    int input_id, input_score;
    int input_command = 1;
    printf("开始录入学生成绩(输入学号-1结束录入):\n");
    while(count <= 50) {
        printf("请输入学号:");
        scanf("%d", &input_id);
        if (input_id == -1) {
            printf("录入结束\n");
            break;
        }
        printf("请输入成绩:");
        scanf("%d", &input_score);
        students[count].id = input_id;
        students[count].score = input_score;
        count++;
    }
    sortStudents(students, count);
    while(input_command != 0) {
        printf("请输入命令(0.推出,1.查询成绩,2.查看成绩排序,3.查看平均分,4.查看最高分,5.查看最低分):");
        scanf("%d", &input_command);
        switch (input_command) {
            case 1:
                int found = 0;
                printf("请输入学号:");
                scanf("%d", &input_id);
                for(int i = 0; i < count; i++) {
                    if (students[i].id == input_id) {
                        printf("成绩为:%d\n", students[i].score);
                        found = 1;
                        break;
                    }
                }
                if (found == 0) {
                    printf("学号不存在\n");
                }
                break;
            case 2:
                printf("成绩排序为:\n");
                for(int i = 0; i < count; i++) {
                    printf("%d %d\n", students[i].id, students[i].score);
                }
                break;
            case 3:
                if (count == 0) return 0.0;
                float sum = 0.0;
                for(int i = 0; i < count; i++) {
                    sum += students[i].score;
                }
                printf("平均分为:%.2f\n", sum / count);
                break;
            case 4:
                printf("最高分为:%d\n", students[0].score);
                break;
            case 5:
                printf("最低分为:%d\n", students[count - 1].score);
                break;
            case 0:
                printf("谢谢使用\n");
                break;
            default:
                printf("输入错误\n");
                break;
        }
    }
    return 0;
}
void sortStudents(struct Student students[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (students[j].score < students[j + 1].score) {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}