#include <stdio.h>
#include <string.h>

#define MAX 100

// Structure for a task
struct Task {
    int taskId;
    char content[100];
    int hours;
    char createdDate[11]; // dd/MM/yyyy
    int status; // 0: Dang lam, 1: Hoan thanh, 2: Khong hoan thanh
};

// Task list
struct Task taskList[MAX];
int taskCount = 0;
int autoId = 1;

// In trang thai
void printStatus(int status) {
    if (status == 0)
        printf("Dang lam");
    else if (status == 1)
        printf("Hoan thanh");
    else
        printf("Khong hoan thanh");
}

// Hien thi danh sach cong viec
void showTaskList() {
    if (taskCount == 0) {
        printf("Danh sach cong viec rong!\n");
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        printf("\nMa cong viec: %d", taskList[i].taskId);
        printf("\nNoi dung: %s", taskList[i].content);
        printf("\nThoi gian thuc hien: %d gio", taskList[i].hours);
        printf("\nNgay tao: %s", taskList[i].createdDate);
        printf("\nTrang thai: ");
        printStatus(taskList[i].status);
        printf("\n--------------------------");
    }
}

// Them cong viec moi
void addTask() {
    struct Task t;

    t.taskId = autoId++;

    printf("Nhap noi dung cong viec: ");
    getchar();
    fgets(t.content, sizeof(t.content), stdin);
    t.content[strcspn(t.content, "\n")] = '\0';

    printf("Nhap thoi gian can thuc hien (gio): ");
    scanf("%d", &t.hours);

    printf("Nhap ngay tao (dd/MM/yyyy): ");
    scanf("%s", t.createdDate);

    t.status = 0; // Dang lam

    taskList[taskCount++] = t;
    printf("Them cong viec thanh cong!\n");
}

// Cap nhat noi dung cong viec
void updateTaskContent() {
    int id;
    printf("Nhap ma cong viec can cap nhat: ");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].taskId == id) {
            printf("Nhap noi dung moi: ");
            getchar();
            fgets(taskList[i].content, sizeof(taskList[i].content), stdin);
            taskList[i].content[strcspn(taskList[i].content, "\n")] = '\0';
            printf("Cap nhat noi dung thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay cong viec!\n");
}

// Chuyen trang thai cong viec
void changeTaskStatus() {
    int id, choice;
    printf("Nhap ma cong viec can chuyen trang thai: ");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].taskId == id) {
            if (taskList[i].status != 0) {
                printf("Chi co the doi trang thai cho cong viec dang lam!\n");
                return;
            }

            printf("1. Hoan thanh\n");
            printf("2. Khong hoan thanh\n");
            printf("Chon trang thai moi: ");
            scanf("%d", &choice);

            if (choice == 1)
                taskList[i].status = 1;
            else if (choice == 2)
                taskList[i].status = 2;
            else {
                printf("Lua chon khong hop le!\n");
                return;
            }

            printf("Chuyen trang thai thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay cong viec!\n");
}

// Loc cong viec theo trang thai
void filterByStatus() {
    int status;
    printf("Chon trang thai can loc (0-Dang lam, 1-Hoan thanh, 2-Khong HT): ");
    scanf("%d", &status);

    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].status == status) {
            printf("\nMa cong viec: %d", taskList[i].taskId);
            printf("\nNoi dung: %s", taskList[i].content);
            printf("\nTrang thai: ");
            printStatus(taskList[i].status);
            printf("\n----------------------");
        }
    }
}

// Ham main
int main() {
    int choice;

    do {
        printf("\n----------- MENU -----------\n");
        printf("1. Hien thi danh sach cong viec\n");
        printf("2. Them cong viec moi\n");
        printf("3. Cap nhat noi dung cong viec\n");
        printf("4. Chuyen trang thai cong viec\n");
        printf("5. Loc cong viec theo trang thai\n");
        printf("6. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                showTaskList();
                break;
            case 2:
                addTask();
                break;
            case 3:
                updateTaskContent();
                break;
            case 4:
                changeTaskStatus();
                break;
            case 5:
                filterByStatus();
                break;
            case 6:
                printf("Da thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 6);

    return 0;
}
