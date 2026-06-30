#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char base64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

char *base64_encode(const unsigned char *input, size_t len) {
    size_t out_len = 4 * ((len + 2) / 3);

    char *output = malloc(out_len + 1);
    if (output == NULL) {
        return NULL;
    }

    size_t i = 0;
    size_t j = 0;

    while (i < len) {
        unsigned int octet_a = i < len ? input[i++] : 0;
        unsigned int octet_b = i < len ? input[i++] : 0;
        unsigned int octet_c = i < len ? input[i++] : 0;

        unsigned int triple = (octet_a << 16) | (octet_b << 8) | octet_c;

        output[j++] = base64_table[(triple >> 18) & 0x3F];
        output[j++] = base64_table[(triple >> 12) & 0x3F];
        output[j++] = base64_table[(triple >> 6) & 0x3F];
        output[j++] = base64_table[triple & 0x3F];
    }

    if (len % 3 == 1) {
        output[out_len - 1] = '=';
        output[out_len - 2] = '=';
    } else if (len % 3 == 2) {
        output[out_len - 1] = '=';
    }

    output[out_len] = '\0';

    return output;
}

int main(void) {
    const char *str = "hello world";

    char *encoded = base64_encode((const unsigned char *)str, strlen(str));
    if (encoded == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    printf("%s\n", encoded);

    free(encoded);
    return 0;
}