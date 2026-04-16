#include "hash.c"
#include <stdlib.h>

typedef struct {
    byte* data;
    u64 len;
} view;


view loadFile_view(const char* path){
    FILE* fp = fopen(path, "rb");
    if(!fp){
        fprintf(stderr, "[Warning], failed to open file '%s'\n\t", path);
        perror("");
        return (view){0};
    }
    fseek(fp, 0l, SEEK_END);
    u64 len = (u64)ftell(fp);
    rewind(fp);
    if(!len && 0){ // potentally harmful work around for os marked "empty files"
        int ch = 0;
        while((ch = fgetc(fp)) != EOF)len++;
    }
    //byte* buff = PUSH_ARR(glob, byte, len+1);
    byte* buff = (byte*)malloc(len+1);
    if(!buff){
        fprintf(stderr, "[Error], failed to allocate enough space for file'%s'\n\t", path);
        fclose(fp);
        return (view){0};
    }
    u64 temp = fread(buff, sizeof(byte), len, fp);
    if(temp != len && feof(fp) != 0){
        fprintf(stderr, "[Warning], expected '%zu' bytes from file, got '%zu' instead\n\t", len, temp);
        perror("");
        len = temp;
    }
    buff[len] = 0;
    fclose(fp);
    return (view){
        .data = buff,
        .len = len,
    };
}

void hashFile(const char* path){
    byte digest[32] = {0};
    view file = loadFile_view(path);
    hashCust(file.data, file.len, digest);
    for(int i = 0; i < 32; i++) printf("%02x", digest[i]);
    printf(":'%s'\n", path);
    free(file.data);
}

int main(int c, char** v){
    putc(10, stdout);
    if(c == 1){
        printf("no input\n");
        return 0;
    }
    for(int i = 1; i < c; i++){
        hashFile(v[i]);
    }
    putc(10, stdout);
    return 0;
}
