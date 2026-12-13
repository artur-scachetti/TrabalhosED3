#include "../../include/ordenationTools.h"
#include "../../include/t1Tools.h"

int intCmp(int a, int b) {

    if((a == -1) && (b == -1))
        return 0;
    
    if(((a < b) && a != -1) || b == -1)
        return -1;

    if((a > b) || a == -1)
        return 1;

    return 0;
}

int charCmp(const char a, const char b) {

    if((a == '$') && (b == '$'))
        return 0;
    
    if(((strcmp(a,b) < 0) && a != '$') || b == '$')
        return -1;
    
    if((strcmp(a,b) > 0) || a == '$')
        return 1;

    return 0;
}

int abbCmp(const char a[2], const char b[2]) {

    if((strncmp(a, "$$", 2) == 0) && (strncmp(b, "$$", 2) == 0))
        return 0;
    
    if(((strncmp(a, b, 2) < 0) && (strncmp(a, "$$", 2) != 0)) || (strncmp(b, "$$", 2) == 0))
        return -1;

    if((strncmp(a, b, 2) < 0) || strncmp(a, "$$", 2) == 0)
        return 1;

    return 0;
}

int strCmp(const char* a, const char* b) {

    if((a[0] == '\0') && (b[0] == '\0'))
        return 0;
    
    if(((strcmp(a,b) < 0) && a[0] != '\0') || b[0] == '\0')
        return -1;
    
    if((strcmp(a,b) > 0) || a[0] == '\0')
        return 1;

    return 0;
}

argsOrd* determineArgsOrd(int n) {

    argsOrd* args = (argsOrd*)calloc(n, sizeof(argsOrd));
        if (args == NULL)
            return NULL;

    for (int i = 0; i < n; i++) {
        
        int m;
        char field[100];

        if (scanf("%d %99s", &m, field) != 2 || m < 1 || m > n) {
            free(args);
            return NULL;
        }

        args[m - 1].order = m;
        strcpy(args[m - 1].fieldName, field);
        args[m - 1].fieldMode = 0;
    }

    return args;
}