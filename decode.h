#include<stdio.h>
#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * decoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

// #define MAX_SECRET_BUF_SIZE 1
// #define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
// #define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    char *dec_file;
    FILE *fptr_dec_file;

    char *scret_fdata;
    FILE *fptr_scret_fdata;
    int extn_size;
    int secret_fsize;

    char *extn_secret_fdata;

} DecodeInfo;


/* Encoding function prototype */

/* Check operation type */


/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(int argc,char *argv[], DecodeInfo *encInfo);

Status open_decodfiles(DecodeInfo *decInfo);

Status open_secretfile(DecodeInfo *decInfo);
/* Perform the encoding */
Status do_decoding(DecodeInfo *encInfo);

/* Copy bmp image header */
Status skip_bmp_header_dec(FILE *fptr_dec_file);

/* Store Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

// Encode secret file size
Status decode_secret_file_extn_size(DecodeInfo *encInfo);


/* Encode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *encInfo);

/* Encode secret file size */
Status decode_secret_file_size(DecodeInfo *encInfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *encInfo);

/* Encode a byte into LSB of image data array */
char decode_byte_from_lsb(char *buffer);

//  encode secrete file extn size
int decode_bytesize_to_lsb(char *buffer);

/* Copy remaining image bytes from src to stego image after encoding */
#endif
