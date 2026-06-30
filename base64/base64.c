#include<stdio.h>
#include<stdlib.h>
#include <string.h>

char get_char(unsigned char a) {
    if (a >= 0 && a <= 25) {
        return 'A' + a;
    } else if (a >= 26 && a <= 51) {
        return 'a' + (a-26);
    } else if (a >= 52 && a <= 61) {
        return '0' + (a-52);
    } else if (a == 62) {
        return '+';
    } else if (a == 63) {
        return '/';
    }
    return 0;
}

static char *transfer(const char *str) {
    
    const char *q = str;
   
    int l = strlen(str);
    int out_len = ((l + 2) / 3) * 4;
    char *output = malloc(out_len + 1);
    char *p = output;
    printf("len is %d\n" ,l);
    for (int i = 0;i < l / 3;i++) {
        p[0] = get_char( (q[0] & 0xfc) >> 2 );
        p[1] = get_char( ((q[0] & 0x03) << 4) | ((q[1] & 0xf0) >> 4) );
        p[2] = get_char( ((q[1] & 0x0f) << 2) | ((q[2] & 0xc0) >> 6) );
        p[3] = get_char( q[2] & 0x3f );

        p += 4;
        q += 3;
    }
    if (l % 3 == 1) {
        p[0] = get_char((q[0] & 0xfc) >> 2);
        p[1] = get_char((q[0] & 0x03) << 4);
        p[2] = '=';
        p[3] = '=';
    } else if (l % 3 == 2) {
        p[0] = get_char((q[0] & 0xfc) >> 2);
        p[1] = get_char( ((q[0] & 0x03) << 4) | ((q[1] & 0xf0) >> 4) );
        p[2] = get_char((q[1] & 0x0f) << 2);
        p[3] = '=';
    }
    p += 4;
    *p = '\0';

    return output;
}

int main() {
    // char str[100];
    // printf("请输入字符串: ");
    // scanf("%s", str);
    const char * str= "hello world12312321";
    printf("base64 %s --> %s\n", str, transfer(str));
    printf("hello world\n");
}