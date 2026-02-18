#include <stdio.h>
#include<stdlib.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    // printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    // printf("height = %u\n", height);

    // Return image capacity
    //printf("image file capacity width = %d ,height = %d, total =  %d\n", width, height ,width * height * 3);
    return width * height * 3;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
      printf("INFO: Opening required files\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->src_image_fname);
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }
     printf("INFO: Opened %s\n",encInfo->secret_fname);
    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }
       printf("INFO: Opened %s\n",encInfo->stego_image_fname);
    // No failure return e_success
    return e_success;
}
OperationType check_operation_type(char *argv[])
{

    // IF Checkint argv[1] is "-e" -> return e_encode
    if (!strcmp(argv[1], "-e"))
    {
        return e_encode;
    }
    // ELSE FI -> checking argv[i] is "-d" -> return e_decode
    else if (!strcmp(argv[1], "-d"))
    {
        return e_decode;
    }
    // Else -> return e_unsupported
    else
        return e_unsupported;
}
Status read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    
    char *ch;
    if (ch = strstr(argv[2], ".bmp"))
    {
        if (!strcmp(ch, ".bmp"))
        {
            encInfo->src_image_fname = argv[2];
        }
        else
            return e_failure;
    }
    else{
        printf("./a.out: Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        exit(0);
    }
    int flag = 1;
    // if(strcmp(argv[3],secret))
    char *str[] = {".txt", ".c", ".sh"};
    for (int i = 0; i < 3; i++)
    {
        if (ch = strstr(argv[3], str[i]))
        {
            if (strcmp(ch, str[i]) == 0)
            {
                encInfo->extn_secret_file = ch;
                encInfo->secret_fname = argv[3];
                flag = 0;
            }
        }
    }
    if (flag)
    {  
       printf("./a.out: Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        exit(0);
    }

    if (argc > 4)
    {
        if (ch = strstr(argv[4], ".bmp"))
        {
            if (strcmp(ch, ".bmp") == 0)
            {
                encInfo->stego_image_fname = argv[4];
            }
        }
    }
    else{
        printf("INFO: Output File not mentioned. Creating Output.bpm as default\n");
        encInfo->stego_image_fname = "output.bmp";
    return e_success;
    }
}
Status do_encoding(EncodeInfo *encInfo)
{
     printf("Selected Encoding !!!\n");
    if (open_files(encInfo) == e_success)
    {   printf("INFO: Done\nINFO: ## Encoding Procedure Started ##\n");
        if (check_capacity(encInfo) == e_success)
        {
            if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                if (encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)
                    {
                        if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                if (encode_secret_file_data(encInfo) == e_success)
                                {
                                    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success);
                                    else{
                                        printf("INFO: Terminate at copy_remaining_imag_data\n");
                                        return e_failure;
                                    }
                                }
                                else{
                                    printf("INFO: Terminate at encode_secret_file_data\n");
                                    return e_failure;
                                }
                            }
                            else{
                                printf("INFO: Terminate at encode_secret_file_data\n"); 
                            return e_failure;
                            }
                        }
                        else{
                            printf("INFO: Terminate at encode_secret_file_extn\n"); 
                        return e_failure;
                        }
                    }
                    else{
                        printf("INFO: Terminate at encode_secret_file_extn_size\n"); 
                    return e_failure;
                    }
                }
                else{
                    printf("INFO: Terminate at encode_magic_string\n"); 
                return e_failure;
                }
            }
            else{
                printf("INFO: Terminate at copy_header_bmp\n"); 
            return e_failure;
            }
        }
        else{
            printf("INFO: Terminate at check capacity\n"); 
        return e_failure;
        }
    }
    else{
        printf("INFO: Terminate at open files\n"); 
    return e_failure;
    }
}
Status check_capacity(EncodeInfo *encInfo)
{
    printf("INFO: Checking for %s size\n",encInfo->secret_fname);
    encInfo->size_image_file = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    if(encInfo->size_secret_file){
        printf("INFO: Done Not Empty\n");
    }
    int Encoding_things = 54 + (2 + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file) * 8;
    printf("INFO: Checking for %s capacity to handle %s\n",encInfo->src_image_fname,encInfo->secret_fname);
    if (encInfo->size_image_file > encInfo->size_secret_file)
    {
        printf("INFO: Done. Found OK\n");
        return e_success;
    }
    else
        return e_failure;
}
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    printf("INFO: Copying Image Header\n");
    rewind(fptr_src_image);
    char buffer[54];
    fread(buffer, 54, 1, fptr_src_image);
    fwrite(buffer, 54, 1, fptr_dest_image);
    printf("INFO: Done\n");
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        int get = (data & 1 << i) >> i;
        image_buffer[i] = image_buffer[i] & ~1;
        image_buffer[i] = image_buffer[i] | get;
    }
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("INFO: Magic String Signature\n");
    encode_data_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    printf("INFO: Done\n");
    return e_success;
}
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];
    int i;
    for (i = 0; i < size; i++)
    {
        fread(buffer, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], buffer);
        fwrite(buffer, 8, 1, fptr_stego_image);
    }

    return e_success;
}
Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
    printf("INFO: %s File Extension Size\n",encInfo->secret_fname);
    char buffer[32];
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_bytesize_to_lsb(extn_size, buffer);
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);
     printf("INFO: Done\n");
    return e_success;
}
Status encode_bytesize_to_lsb(int data, char *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        int get = (data & (1 << i)) >> i;
        image_buffer[i] = image_buffer[i] & (~1);
        image_buffer[i] = image_buffer[i] | get;
    }
    return e_success;
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    printf("INFO: %s File Extension\n",encInfo->secret_fname);
    encode_data_to_image(file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    printf("INFO: Done\n");
    return e_success;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    printf("INFO: %s File Size\n",encInfo->secret_fname);
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_bytesize_to_lsb(file_size, buffer);
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);
      printf("INFO: Done\n");
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("INFO: %s File Data\n",encInfo->secret_fname);   
    rewind(encInfo->fptr_secret);
    char file_data[encInfo->size_secret_file];
    fread(file_data, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    file_data[encInfo->size_secret_file] = '\0';
    encode_data_to_image(file_data, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image);
      printf("INFO: Done\n");
    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    printf("INFO: Copying left Over Data\n");
    char ch;
    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    printf("INFO: Done\nINFO: ## Encoding Done Successfully ##\n");
    return e_success;
}