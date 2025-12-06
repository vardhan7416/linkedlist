#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char image[50];
    struct Node *next;
    struct Node *prev;
};

struct Node *head = NULL;
struct Node *current = NULL;

struct Node* createNode(char img[]) {
    struct Node *newNode = (struct Node *) malloc(sizeof(struct Node));
    strcpy(newNode->image, img);
    newNode->next = newNode->prev = NULL;
    return newNode;
}

void addImage() {
    char img[50];
    printf("Enter image name: ");
    scanf("%s", img);

    struct Node *newNode = createNode(img);

    if (head == NULL) {
        head = newNode;
        head->next = head;
        head->prev = head;
        current = head;
    } else {
        struct Node *last = head->prev;
        last->next = newNode;
        newNode->prev = last;
        newNode->next = head;
        head->prev = newNode;
    }
    printf("Image Added!\n");
}

void deleteImage() {
    if (head == NULL) {
        printf("No images to delete!\n");
        return;
    }

    struct Node *temp = current;

    if (current->next == current) {
        head = NULL;
        current = NULL;
    } else {
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        if (temp == head)
            head = temp->next;
        current = temp->next;
    }

    printf("Deleted: %s\n", temp->image);
    free(temp);
}

void nextPhoto() {
    if (current == NULL) {
        printf("No images!\n");
        return;
    }
    current = current->next;
    printf("Now Viewing: %s\n", current->image);
}

void prevPhoto() {
    if (current == NULL) {
        printf("No images!\n");
        return;
    }
    current = current->prev;
    printf("Now Viewing: %s\n", current->image);
}

void displayAll() {
    if (head == NULL) {
        printf("No images in slideshow\n");
        return;
    }
    struct Node *temp = head;
    printf("Images in Slideshow:\n");
    do {
        printf("%s ", temp->image);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

int main() {
    int ch;
    while (1) {
        printf("\n--- Photo Viewer Slideshow ---\n");
        printf("1. Add Image\n");
        printf("2. Delete Current Image\n");
        printf("3. Next Photo\n");
        printf("4. Previous Photo\n");
        printf("5. Display All Photos\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addImage(); break;
            case 2: deleteImage(); break;
            case 3: nextPhoto(); break;
            case 4: prevPhoto(); break;
            case 5: displayAll(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}