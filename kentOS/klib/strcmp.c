int strcmp(const char *str1, const char *str2) {
    int a = 0;
        for (a = 0; str1[a] == str2[a]; a++) { 
        if (str1[a] == '\0') {
            return 1; 
        }
    }

    return 0;
}
