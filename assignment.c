// Kabeu Bartholomew Mwangi --  SCT221-0295/2024
// Rutere Dorcas Wangari --  SCT221-0098/2024
// Kanyi Pettyshain Kariuki -- SCT221-0186/2024
// Chege John Maxwell Mwangi -- SCT221-0190/2024

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define SIZE 10
#define TABLE_SIZE 13  // prime number — reduces collisions

int arr[SIZE]        = {64, 25, 12, 22, 11, 90, 45, 33, 78, 55}; // unsorted
int sorted_arr[SIZE] = {11, 12, 22, 25, 33, 45, 55, 64, 78, 90}; // sorted (for binary)

struct Node {
    int data;
    struct Node* next;
};

struct Node* hashTable[TABLE_SIZE];

void initHashTable() {
    for (int i = 0; i < TABLE_SIZE; i++)
        hashTable[i] = NULL;
}

int hashFunction(int key) {
    return key % TABLE_SIZE;  // maps key to a bucket index
}

void insertHash(int key) {
    int index = hashFunction(key);
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->next = hashTable[index];  // insert at head
    hashTable[index] = newNode;
}

int searchHash(int key) {
    int index = hashFunction(key);
    struct Node* temp = hashTable[index];
    while (temp != NULL) {
        if (temp->data == key) return index;  // found
        temp = temp->next;
    }
    return -1;  // not found
}

int linearSearch(int key) {
    for (int i = 0; i < SIZE; i++) {
        if (arr[i] == key)
            return i;   // return index where found
    }
    return -1;
}

int binarySearch(int key) {
    int low = 0, high = SIZE - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (sorted_arr[mid] == key)
            return mid;
        else if (sorted_arr[mid] < key)
            low = mid + 1;   // search right half
        else
            high = mid - 1;  // search left half
    }
    return -1;
}

void printTime(const char* name, clock_t t1, clock_t t2) {
    double duration = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6; // microseconds
    printf("  %-20s : %.4f microseconds\n", name, duration);
}

int main() {
    int choice, key, result;
    clock_t t1, t2;
    double times[3] = {0, 0, 0};  // store times: [0]=linear, [1]=binary, [2]=hash

    // Load all elements into hash table first
    initHashTable();
    for (int i = 0; i < SIZE; i++)
        insertHash(arr[i]);

    printf("========================================\n");
    printf("   SEARCH ALGORITHM TIMER & COMPARATOR  \n");
    printf("========================================\n");
    printf("Sample Array (unsorted): ");
    for (int i = 0; i < SIZE; i++) printf("%d ", arr[i]);
    printf("\nSorted Array (binary):   ");
    for (int i = 0; i < SIZE; i++) printf("%d ", sorted_arr[i]);
    printf("\n\n");

    printf("Enter the value to search: ");
    scanf("%d", &key);

    int running = 1;
    while (running) {
        printf("\n--- MENU ---\n");
        printf("a. Linear Search\n");
        printf("b. Binary Search\n");
        printf("c. Hashing\n");
        printf("d. Compare all\n");
        printf("e. Exit\n");
        printf("Your choice: ");

        char ch;
        scanf(" %c", &ch);

        switch (ch) {

            case 'a':
                t1 = clock();
                result = linearSearch(key);
                t2 = clock();
                times[0] = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6;
                if (result != -1)
                    printf("  Found %d at index %d (unsorted array)\n", key, result);
                else
                    printf("  %d not found.\n", key);
                printTime("Linear Search", t1, t2);
                break;

            case 'b':
                t1 = clock();
                result = binarySearch(key);
                t2 = clock();
                times[1] = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6;
                if (result != -1)
                    printf("  Found %d at index %d (sorted array)\n", key, result);
                else
                    printf("  %d not found.\n", key);
                printTime("Binary Search", t1, t2);
                break;

            case 'c':
                t1 = clock();
                result = searchHash(key);
                t2 = clock();
                times[2] = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6;
                if (result != -1)
                    printf("  Found %d in hash bucket %d\n", key, result);
                else
                    printf("  %d not found.\n", key);
                printTime("Hashing", t1, t2);
                break;

            case 'd':
                printf("\n--- Running all 3 algorithms ---\n");

                t1 = clock(); linearSearch(key);  t2 = clock();
                times[0] = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6;

                t1 = clock(); binarySearch(key);  t2 = clock();
                times[1] = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6;

                t1 = clock(); searchHash(key);    t2 = clock();
                times[2] = ((double)(t2 - t1)) / CLOCKS_PER_SEC * 1e6;

                printf("\n  %-20s : %.4f microseconds\n", "Linear Search", times[0]);
                printf("  %-20s : %.4f microseconds\n", "Binary Search", times[1]);
                printf("  %-20s : %.4f microseconds\n", "Hashing",       times[2]);

                // Find fastest
                double fastest = times[0];
                char* winner = "Linear Search";
                if (times[1] < fastest) { fastest = times[1]; winner = "Binary Search"; }
                if (times[2] < fastest) { fastest = times[2]; winner = "Hashing"; }
                printf("\n  >> Fastest: %s (%.4f microseconds)\n", winner, fastest);
                break;

            case 'e':
                printf("Exiting...\n");
                running = 0;
                break;

            default:
                printf("  Invalid choice. Try a, b, c, d, or e.\n");
        }
    }
    return 0;
}

