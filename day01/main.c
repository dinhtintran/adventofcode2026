#include <stdio.h>

#define CAPACITY 4096

typedef struct  
{
    int id;
    int count;
} Entry;

Entry table[CAPACITY] = {0};

unsigned int hash_key(int id) 
{
    return (id % CAPACITY);
}

void ht_increment(Entry *table, int id) 
{
    int index = hash_key(id);

    while (table[index].count != 0)
    {
        if (table[index].id == id)
        {
            table[index].count++;
            return;
        }
        index = (index + 1) % CAPACITY;
    }

    table[index].id = id;
    table[index].count = 1;
}

void ht_print(Entry *table)
{
    for(int i = 0;i < CAPACITY;++i)
    {
        if (table[i].count > 0)
        {
            printf("id: %d, count: %d\n", table[i].id, table[i].count);
        }
    }
}

void find_top3(Entry *table)
{
    Entry top1 = {0};
    Entry top2 = {0};
    Entry top3 = {0};

    for(int i = 0;i < CAPACITY;++i)
    {
        if (table[i].count > top1.count)
        {
            top3 = top2;
            top2 = top1;
            top1 = table[i];
        } else if (table[i].count > top2.count) {
            top3 = top2;
            top2 = table[i];
        } else if (table[i].count > top3.count) {
            top3 = table[i];
        }
    }

    printf("Top 1: %d\n", top1.id);
    printf("Top 2: %d\n", top2.id);
    printf("Top 3: %d\n", top3.id);

    printf("result: %d\n", top1.id * top2.id * top3.id);
}

void find_top_from_bottom(Entry *table)
{
    Entry top1, top2, top3 = {0, CAPACITY};

    for(int i = 0;i < CAPACITY;++i)
    {
        if (table[i].count == 0) {
            continue;
        }
        if (table[i].count < top3.count) {
            top1 = top2;
            top2 = top3;
            top3 = table[i];
        } else if (table[i].count < top2.count) {
            top1 = top2;
            top2 = table[i];
        } else if (table[i].count < top1.count) {
            top1 = table[i];
        }
    }

    printf("result part 2: %d\n", top1.id * top2.id * top3.id);
}

int main()
{
    FILE *file = fopen("input.txt", "r");

    int id;

    if (file == NULL) {
        perror("cannot open file");
        return 1;
    }

    while (fscanf(file, "%d", &id) == 1) {
        ht_increment(table, id);
    }

    // ht_print(table);

    // find_top3(table);

    find_top_from_bottom(table);

    fclose(file);
    
    return 0;
}