/* sample test input -- exercises the token types we care about */

int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int x;
    int y;
    char flag;

    x = 10;
    y = add(x, 3);

    if (y > 10) {
        flag = 1;
    } else {
        flag = 0;
    }

    while (x > 0) {
        x = x - 1;
    }

    return 0;
}
