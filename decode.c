#include <stdio.h>
#include<stdlib.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
char dummy[] = "dec_Output";
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)
{
    char *ptr;
    if (ptr = strstr(argv[2], ".bmp"))
    {
        if (!strcmp(ptr, ".bmp"))
        {
            decInfo->dec_file = argv[2];
        }
    }
    else{
        printf("./a.out: Decoding: ./a.out -d <.bmp file> [output file]\n");
        exit(0);
        // return e_failure;
    }
    if (argc > 3)
    {
        decInfo->scret_fdata = argv[3];
    }
    else
    {
        printf("INFO: Output file is not mentioned creating output file with name as Dec_Output\n");
        
        decInfo->scret_fdata = dummy;
    }
    return e_success;
}
Status open_decodfiles(DecodeInfo *decInfo)
{
    decInfo->fptr_dec_file = fopen(decInfo->dec_file, "r");
    // Do Error handling
    if (decInfo->fptr_dec_file == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->dec_file);

        return e_failure;
    }
    else
    {
        printf("INFO: Opened %s\n",decInfo->dec_file);
        return e_success;
    }
}
Status open_secretfile(DecodeInfo *decInfo)
{
    decInfo->fptr_scret_fdata = fopen(decInfo->scret_fdata, "w");
    // Do Error handling
    if (decInfo->fptr_scret_fdata == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->scret_fdata);

        return e_failure;
    }
    // decInfo->fptr_scret_fdata = decInfo->scret_fdata;
    return e_success;
}
Status skip_bmp_header_dec(FILE *fptr_dec_file)
{
    fseek(fptr_dec_file, 54, SEEK_SET);
    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    printf("INFO: ## Decoding Procedure Started ##\nINFO: Decoding Magic String Signature\n");
    char magic_string[3], buffer[8], temp[3];
    int i;
    for (i = 0; i < 2; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_dec_file);
        magic_string[i] = decode_byte_from_lsb(buffer);
    }
    magic_string[i] = '\0';

    int count = 0;
L1 : printf("%27s","Enter magic string : ");
    scanf("%s", temp);
    if ((strcmp(magic_string, temp)) == 0)
    {
        return e_success;
    }
    else
    {
        count++;
        printf("Invalid Entry of magic string!!!\n");
        if(count <= 3){
        printf("--------->");
        goto L1;}
        return e_failure;
    }
    
}
char decode_byte_from_lsb(char *buffer)
{
    char ch = 0;
    int i;
    for (i = 0; i < 8; i++)
    {
        ch = (ch | ((buffer[i] & 1) << i));
    }
    return ch;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{   
    printf("INFO: Decoding Output File Extension Size\n");
    char buffer[32];
    fread(buffer, 32, 1, decInfo->fptr_dec_file);
    decInfo->extn_size = decode_bytesize_to_lsb(buffer);
   
    printf("INFO: Done\n");
    return e_success;
}
int decode_bytesize_to_lsb(char *buffer)
{
    int data = 0, i;
    for (i = 0; i < 32; i++)
    {
        data = (data | ((buffer[i] & 1) << i));
    }
    return data;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{   
    printf("INFO: Decoding Output File Extention\n");
    char extn[decInfo->extn_size + 1], buffer[8];
    int i;
    for (i = 0; i < (decInfo->extn_size); i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_dec_file);
        extn[i] = decode_byte_from_lsb(buffer);
    }
    extn[i] = '\0';
    strcat(dummy,extn);
    strcpy(decInfo->scret_fdata,dummy);

    open_secretfile(decInfo);    
    printf("INFO: Done\n");
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    printf("INFO: Decode Output File Size\n");
    char buffer[32];
    decInfo->secret_fsize = 0;
    fread(buffer, 32, 1, decInfo->fptr_dec_file);
    decInfo->secret_fsize = decode_bytesize_to_lsb(buffer);
    printf("INFO: Done\n");
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{   printf("INFO: Decode Output File Data\n");
    int i;
    char buffer[8], ch = 0;
    for (i = 0; i < decInfo->secret_fsize; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_dec_file);
        ch = decode_byte_from_lsb(buffer);
        fwrite(&ch, 1, 1, decInfo->fptr_scret_fdata);
    }
    printf("INFO: Done\nINFO: ## Decoding Done Successfully ##\n");
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{    printf("Selected Decoding !!!\n");
    if (open_decodfiles(decInfo) == e_success)
    {
        if (skip_bmp_header_dec(decInfo->fptr_dec_file) == e_success)
        {
            if (decode_magic_string(decInfo) == e_success)
            {   printf("INFO: Done\n");
                if (decode_secret_file_extn_size(decInfo) == e_success)
                {
                    if (decode_secret_file_extn(decInfo) == e_success)
                    {
                        if (decode_secret_file_size(decInfo) == e_success)
                        {
                            if (decode_secret_file_data(decInfo) == e_success);
                                
                            else{
                                printf("INFO: Terminated at decode_secret_file_data\n");
                                return e_failure;
                                }
                        }
                        else{
                            printf("INFO: Terminated at decode_secret_file_data\n");
                            return e_failure;
                        }
                    }
                    else{
                        printf("INFO: Terminated at decode_secret_file_size\n");
                        return e_failure;
                        }
                }
                else{
                    printf("INFO: Terminated at decode_secret_file_extn_size\n");
                    return e_failure;
                    }
            }
            else{
                printf("INFO: Terminated at Decode_magic_string\n");
                return e_failure;
                }
        }
        else{
            printf("INFO: Terminated at skip_bmp_header_dec\n");
            return e_failure;
            }
    }
    else{
        printf("INFO: Terminated at Open_decode_files");
        return e_failure;
        }
}