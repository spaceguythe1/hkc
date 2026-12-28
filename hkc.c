#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int GetLangType(char x[]){
    int y = strlen(x);
    int z = 0;

    for(int i = 0; i < y; i++){
        if(x[i] == '.'){
            z = i;
            break;
        }
    }

    if(x[z+1] == 'c' && x[z+2] == '\0'){
        // one means its a c file
        return 1;
    }
    else if(x[z+1] == 'a' && x[z+2] == 's' && x[z+3] == 'm' && x[z+4] == '\0'){
        return 2;
        // two for .asm files (x86_64 Nasm is the only one supported at this point)
    }
    else{
        return 0;
    }
}

int main(int argc, char *argv[]){
    int runafterstatr = 0;
    int ostype = 0;
    // 0 = not recoginsed
    // 1 = linux
    // 2 = windows
    #if defined(_WIN32)
    ostype = 2;
    #elif defined(__linux__)
    ostype = 1;
    #else
    ostype = 0;
    #endif
    if(argc < 2){
        printf("Usage: hkc <FILENAME> <RESULTNAME> <ARGUMENTS>\n");
        return 1;
    };
    if((strcmp(argv[1], "-v")) == 0){
        printf("HKC - Multi Language Compiler Helper; Version 2.0\n");
        return 0;
    }
    if(argc < 3){
        printf("Usage: hkc <FILENAME> <RESULTNAME> <ARGUMENTS>\n");
        return 1;
    };
    printf("Compiling %s...\n", argv[1]);
    int res;
    int langtype = GetLangType(argv[1]);
    if(langtype == 0){
        printf("Unknown Lang Type or GetLangType() has failed!\n");
        return 1;
    }
    char compiler[16384] = "";
    // c
    if(langtype == 1){
        printf("Compiling C...\n");
    strcat(compiler, "gcc ");
    if(argc > 3){
        for(int i = 3; i < argc; i++){
            if((strcmp(argv[i], "-run")) == 0){
                runafterstatr = 1;
            }
            else if((strcmp(argv[i], "-raylib")) == 0){
                if(ostype == 1){strcat(compiler, "-lraylib -lGL -lm -lpthread -ldl -lrt -lX11 ");};
                if(ostype == 2){strcat(compiler, "-lraylib -lopengl32 -lgdi32 -lwinmm ");};
            }
            else{
                strcat(compiler, argv[i]);
                strcat(compiler, " ");
            };
        }
    };
    strcat(compiler, argv[1]);
    strcat(compiler, " -o ");
    strcat(compiler, argv[2]);
    res = system(compiler);
    if(res != 0){
        printf("Compilation failed for some reason.\n");
        return 1;
    };
    printf("Compilation Success.\n");
    if(ostype == 1){
        char chmod[16384] = "chmod +x ";
        strcat(chmod, argv[2]);
        res = system(chmod);
    };
    };
    // end of c

    // asm (x86_64 NASM)
    if(langtype == 2){
        printf("Compiling x86_64 NASM...\n");

        strcat(compiler, "nasm -f elf64 -o output.o ");
        strcat(compiler, argv[1]);
        res = system(compiler);

        if(res != 0){
            printf("Compilation failed for some reason.\n");
            return 1;
        }
        printf("Compilation Success!\n");


        strcpy(compiler, "ld -o ");
        strcat(compiler, argv[2]);
        strcat(compiler, " output.o");
        res = system(compiler);

        if(res != 0){
            printf("Linker failed for some reason.\n");
            return 1;
        }
        printf("Linking Success!\n");

        system("rm output.o");
    }

    if(res != 0){
        printf("Changing permissions to make the output executable failed.\n");
        return 1;
    }
    printf("Permission change to executable Success.\n");
    if(runafterstatr == 1){
        printf("Following -run after a complete Success...\n");
        char ar[16384] = "";
        if(ostype == 1){strcat(ar, "./");};
        strcat(ar, argv[2]);
        if(ostype == 2){strcat(ar, ".exe");};
        system(ar);
    }
    else{
        printf("Complete Success!\n");
    };
    return 0;
};
