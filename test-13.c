#include <stdio.h>
int main() {
    struct Person {
        char name[10];
        char phone[12];
        char email[30];
    };
    struct Person persons[50];
    struct Person *p = persons;
    int count = 0;
    char name[10];
    char *p1 = name;
    char phone[12];
    char email[30];
    int input_command = 1;
    int flag = 0;
    printf("开始录入联系人信息(输入姓名1结束录入):\n");
    while (count < 50) {
        printf("请输入姓名:");
        scanf("%s", name);
        if (*p1 == '1') {
            printf("录入结束\n");
            break;
        }
        printf("请输入手机号:");
        scanf("%s", phone);
        printf("请输入邮箱:");
        scanf("%s", email);
        {
            char *src = name;
            char *dest = p->name;
            while (*src != '\0') {
                *dest = *src;
                dest++;
                src++;
            }
            *dest = '\0';
        }
        {
            char *src = phone;
            char *dest = p->phone;
            while (*src != '\0') {
                *dest = *src;
                dest++;
                src++;
            }
            *dest = '\0';
        }
        {
            char *src = email;
            char *dest = p->email;
            while (*src != '\0') {
                *dest = *src;
                dest++;
                src++;
            }
            *dest = '\0';
        }
        count++;
        p++;
    }
    struct Person *ptrs[50];
    for (int i = 0; i < count; i++) {
        ptrs[i] = &persons[i];
    }
    while (input_command !=0) {
        printf("请输入命令(0.退出,1.查询联系人,2.删除联系人,3.按照姓名排序):");
        scanf("%d", &input_command);
        switch (input_command) {
            case 1:
                printf("请输入姓名:");
                scanf("%s", name);
                int found = 0;
                int index = 0;
                for (int i = 0; i < count; i++) {
                    int k = 0;
                    int is_match = 1;
                    while (is_match == 1) {
                        char char_from_list = ptrs[i]->name[k];
                        char char_from_input = name[k];
                        if (char_from_list != char_from_input) {
                            is_match = 0;
                    } else if(char_from_list == '\0' && char_from_input == '\0') {
                        found = 1;
                        index = i;
                        break;
                    }
                    k++;
                    }
                }
            if (found == 1) {
                printf("姓名:%s\n电话号码:%s\n邮箱:%s\n", ptrs[index]->name, ptrs[index]->phone, ptrs[index]->email);
            } else {
                printf("联系人不存在\n");
            }
            break;
            case 2:
                printf("请输入姓名:");
                scanf("%s", name);
                int found_1 = 0;
                int index_1 = 0;
                for (int i = 0; i < count; i++) {
                    int k = 0;
                    int is_match = 1;
                    while (is_match == 1) {
                        char char_from_list = ptrs[i]->name[k];
                        char char_from_input = name[k];
                        if (char_from_list != char_from_input) {
                            is_match = 0;
                    } else if(char_from_list == '\0' && char_from_input == '\0') {
                        found_1 = 1;
                        index_1 = i;
                        break;
                    }
                    k++;
                    }
                }
                if (found_1 == 1) {
                    for (int j = index_1; j < count - 1; j++) {
                        ptrs[j] = ptrs[j + 1];
                    }
                    count--;
                    printf("删除成功\n");
                } else {
                    printf("联系人不存在\n");
                }
                break;
            case 3:
                for (int i = 0; i < count; i++) {
                    for (int j = 0; j < count - i - 1; j++) {
                        while(flag == 0) {
                            int k = 0;
                            if (*(ptrs[j]->name + k) > *(ptrs[j + 1]->name + k)) {
                                flag = 1;
                            } else if (*(ptrs[j]->name + k) < *(ptrs[j + 1]->name + k)) {
                                flag = -1;
                            } else if (*(ptrs[j]->name + k) == '\0' && *(ptrs[j + 1]->name + k) != '\0') {
                                flag = -1;
                            } else if (*(ptrs[j]->name + k) != '\0' && *(ptrs[j + 1]->name + k) == '\0') {
                                flag = 1;
                            }else{
                                flag = 0;
                            }
                            k++;
                        }
                        if (flag == 1) {
                            struct Person *temp = ptrs[j];
                            ptrs[j] = ptrs[j + 1];
                            ptrs[j + 1] = temp;
                        }
                        flag = 0;
                    }
                }
                printf("排序完成\n");
                for (int i = 0; i < count; i++) {
                    printf("%s\n", ptrs[i]->name);
                }
                break;
        }
    }
    return 0;
}