#include <cstdio>

unsigned char HexToChar(char high, char low)
{
    if (high == '0' && low == '0')
        return '\n';

    int h = (high >= 'A') ? (high - 'A' + 10) : (high - '0');
    int l = (low >= 'A') ? (low - 'A' + 10) : (low - '0');
    return (unsigned char)(h * 16 + l);
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage: ./decode <input.bin> <output.cpp>\n");
        return 1;
    }

    FILE *in = fopen(argv[1], "rb");
    if (!in)
    {
        printf("Cannot open %s\n", argv[1]);
        return 1;
    }

    FILE *out = fopen(argv[2], "wb");
    if (!out)
    {
        printf("Cannot open %s\n", argv[2]);
        fclose(in);
        return 1;
    }

    char pair[2];
    while (fread(pair, 1, 2, in) == 2)
    {
        if (pair[0] == '\n' || pair[0] == '\r')
            break;
        unsigned char ch = HexToChar(pair[0], pair[1]);
        fwrite(&ch, 1, 1, out);
    }

    fclose(in);
    fclose(out);
    printf("Decoded successfully to %s\n", argv[2]);
    return 0;
}