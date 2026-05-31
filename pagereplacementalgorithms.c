#include <stdio.h>
#include <stdbool.h>

#define MAX_PAGES 100
#define MAX_FRAMES 10

void displayFrames(int frames[], int capacity) {
    for (int i = 0; i < capacity; i++) {
        if (frames[i] != -1) {
            printf(" %d ", frames[i]);
        } else {
            printf(" - "); 
        }
    }
    printf("\n");
}

bool searchPage(int page, int frames[], int capacity) {
    for (int i = 0; i < capacity; i++) {
        if (frames[i] == page) {
            return true;
        }
    }
    return false;
}

void fifo(int pages[], int n, int capacity) {
    int frames[MAX_FRAMES];
    int page_faults = 0;
    int index = 0; 
    for (int i = 0; i < capacity; i++) frames[i] = -1;

    printf("\n--- FIFO Page Replacement Simulation ---\n");
    for (int i = 0; i < n; i++) {
        printf("Ref %d ->", pages[i]);
        
        if (!searchPage(pages[i], frames, capacity)) {
            // Page Fault occurs
            frames[index] = pages[i];
            index = (index + 1) % capacity; 
            page_faults++;
            displayFrames(frames, capacity);
        } else {
        
            printf(" Hit\n");
        }
    }
    printf("Total Page Faults (FIFO): %d\n", page_faults);
}
void optimal(int pages[], int n, int capacity) {
    int frames[MAX_FRAMES];
    int page_faults = 0;

    for (int i = 0; i < capacity; i++) frames[i] = -1;

    printf("\n--- Optimal Page Replacement Simulation ---\n");
    for (int i = 0; i < n; i++) {
        printf("Ref %d ->", pages[i]);

        if (!searchPage(pages[i], frames, capacity)) {
            page_faults++;
            bool placed = false;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    frames[j] = pages[i];
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                int victim_index = -1;
                int farthest = i; 

                for (int j = 0; j < capacity; j++) {
                    int k;
                    for (k = i + 1; k < n; k++) {
                        if (frames[j] == pages[k]) {
                            if (k > farthest) {
                                farthest = k;
                                victim_index = j;
                            }
                            break;
                        }
                    }
                    if (k == n) {
                        victim_index = j;
                        break;
                    }
                }
                frames[victim_index] = pages[i];
            }
            displayFrames(frames, capacity);
        } else {
            printf(" Hit\n");
        }
    }
    printf("Total Page Faults (Optimal): %d\n", page_faults);
}
void lru(int pages[], int n, int capacity) {
    int frames[MAX_FRAMES];
    int last_used[MAX_FRAMES];
    int page_faults = 0;

    for (int i = 0; i < capacity; i++) {
        frames[i] = -1;
        last_used[i] = 0;
    }

    printf("\n--- LRU Page Replacement Simulation ---\n");
    for (int i = 0; i < n; i++) {
        printf("Ref %d ->", pages[i]);

        if (!searchPage(pages[i], frames, capacity)) {
        
            page_faults++;
            bool placed = false;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    frames[j] = pages[i];
                    last_used[j] = i; 
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                int victim_index = 0;
                int min_time = last_used[0];

                for (int j = 1; j < capacity; j++) {
                    if (last_used[j] < min_time) {
                        min_time = last_used[j];
                        victim_index = j;
                    }
                }
                frames[victim_index] = pages[i];
                last_used[victim_index] = i;
            }
            displayFrames(frames, capacity);
        } else {
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == pages[i]) {
                    last_used[j] = i;
                    break;
                }
            }
            printf(" Hit\n");
        }
    }
    printf("Total Page Faults (LRU): %d\n", page_faults);
}

int main() {
    int pages[MAX_PAGES];
    int n, capacity;

    printf("Enter number of reference pages: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_PAGES) {
        printf("Invalid page count.\n");
        return 1;
    }

    printf("Enter the page reference string: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of memory frames: ");
    if (scanf("%d", &capacity) != 1 || capacity <= 0 || capacity > MAX_FRAMES) {
        printf("Invalid frame capacity.\n");
        return 1;
    }
    fifo(pages, n, capacity);
    optimal(pages, n, capacity);
    lru(pages, n, capacity);

    return 0;
}

