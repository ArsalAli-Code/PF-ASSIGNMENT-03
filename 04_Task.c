#include <stdio.h>
#include <string.h>

struct Book
{
    int id;
    int popularity;
    int lastAccess;
};

int findBook(struct Book shelf[], int capacity, int id)
{
    for (int i = 0; i < capacity; i++)
        if (shelf[i].id == id)
            return i;
    return -1;
}

int findEmpty(struct Book shelf[], int capacity)
{
    for (int i = 0; i < capacity; i++)
        if (shelf[i].id == -1)
            return i;
    return -1;
}

int findLeastRecent(struct Book shelf[], int capacity)
{
    int index = 0;
    for (int i = 1; i < capacity; i++)
        if (shelf[i].lastAccess < shelf[index].lastAccess)
            index = i;
    return index;
}

int main()
{
    int capacity, Q;
    printf("Enter shelf capacity and number of operations: ");
    scanf("%d %d", &capacity, &Q);
    struct Book shelf[capacity];
    for (int i = 0; i < capacity; i++)
        shelf[i].id = -1;
    int time = 1;

    while (Q--)
    {
        char op[10];
        printf("Enter operation (ADD x y or ACCESS x): ");
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0)
        {
            int x, y;
            scanf("%d %d", &x, &y);
            int pos = findBook(shelf, capacity, x);
            if (pos != -1)
            {
                shelf[pos].popularity = y;
                shelf[pos].lastAccess = time++;
            }
            else
            {
                int empty = findEmpty(shelf, capacity);
                if (empty != -1)
                {
                    shelf[empty].id = x;
                    shelf[empty].popularity = y;
                    shelf[empty].lastAccess = time++;
                }
                else
                {
                    int removeIndex = findLeastRecent(shelf, capacity);
                    shelf[removeIndex].id = x;
                    shelf[removeIndex].popularity = y;
                    shelf[removeIndex].lastAccess = time++;
                }
            }
        }
        else if (strcmp(op, "ACCESS") == 0)
        {
            int x;
            scanf("%d", &x);
            int pos = findBook(shelf, capacity, x);
            if (pos == -1)
                printf("-1\n");
            else
            {
                printf("%d\n", shelf[pos].popularity);
                shelf[pos].lastAccess = time++;
            }
        }
        else
        {
            printf("Invalid operation.\n");
        }
    }

    return 0;
}