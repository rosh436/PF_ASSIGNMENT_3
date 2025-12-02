//TYPE IN THE INPUT YOURSELF LIKE
/*2 5
ADD 101 50
ADD 102 30
ACCESS 101
ADD 103 40
ACCESS 102 AND YOU WOULD GET THE OUTPUT*/
#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastUsed;   // to track least recently accessed
};

int findBook(struct Book shelf[], int cap, int id){
	int i;
    for (i = 0; i < cap; i++) {
        if (shelf[i].id == id)
            return i;
    }
    return -1;
}

int findEmptySlot(struct Book shelf[], int cap){
	int i;
    for (i = 0; i < cap; i++){
        if (shelf[i].id == -1)    // empty = id = -1
            return i;
    }
    return -1;
}

int findLeastRecentlyUsed(struct Book shelf[], int cap){
    int idx = -1, i;
    int minTime = 1e9;

    for (i = 0; i < cap; i++){
        if (shelf[i].lastUsed < minTime){
            minTime = shelf[i].lastUsed;
            idx = i;
        }
    }
    return idx;
}

int main(){
    int capacity, Q, i;
    scanf("%d %d", &capacity, &Q);

    struct Book shelf[capacity];

    // initialize shelf (empty)
    for (i = 0; i < capacity; i++){
        shelf[i].id = -1;   // means empty
        shelf[i].popularity = 0;
        shelf[i].lastUsed = 0;
    }

    int currentTime = 1;

    char cmd[10];
    int x, y;

    while (Q--) {
        scanf("%s", cmd);

        if (strcmp(cmd, "ADD") == 0){
            scanf("%d %d", &x, &y);

            int idx = findBook(shelf, capacity, x);

            if (idx != -1) {  // if book already exists, update popularity
                shelf[idx].popularity = y;
                shelf[idx].lastUsed = currentTime++;
            }
            else {
                int empty = findEmptySlot(shelf, capacity);

                if (empty != -1) {     // add to empty slot
                    shelf[empty].id = x;
                    shelf[empty].popularity = y;
                    shelf[empty].lastUsed = currentTime++;
                }
                else {
                    int lru = findLeastRecentlyUsed(shelf, capacity);

                    shelf[lru].id = x;
                    shelf[lru].popularity = y;
                    shelf[lru].lastUsed = currentTime++;
                }
            }
        }

        else if (strcmp(cmd, "ACCESS") == 0){
            scanf("%d", &x);

            int idx = findBook(shelf, capacity, x);

            if (idx == -1){
                printf("-1\n");
            } else {
                printf("%d\n", shelf[idx].popularity);
                shelf[idx].lastUsed = currentTime++;
            }
        }
    }

    return 0;
}

