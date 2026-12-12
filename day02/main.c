#include <stdio.h>
#include <stdlib.h>

const char colors[] = "roygbv";

int color_to_index(char ch)
{
    // roygbv
    for (int i = 0;i <= 5;++i)
    {
        if (colors[i] == ch) return i;
    }

    return -1;
}

int calculate_distance(int current, int target)
{
    int distance = target - current;

    if (distance <= 0)
    {
        distance += 6;
    }

    return distance;
}

int main()
{
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        perror("cannot open file");
        return 1;
    }

    int ch;

    int current = 0;
    int total_distance = 0;

    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == '\n' || ch == '\r')
        {
            continue;
        }

        int target = color_to_index(ch);

        if (target == -1) continue;

        int distance = calculate_distance(current, target);
        total_distance += distance;

        current = target;

        // printf("%c\n", ch);
        // printf("%d\n", color_to_index(ch));
    }

    printf("%d\n", total_distance);

    fclose(file);

    return 0;
}