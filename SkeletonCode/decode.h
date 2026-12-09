#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 8

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *src_image_fname;
    FILE *fptr_src_image;
    // uint image_capacity;
    // uint bits_per_pixel;
    // char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;
    int secret_file_exten_size;


    /* Stego Image Info */
    char *output_fname;
    FILE *fptr_stego_image;

} DecodeInfo;


/* Encoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decinfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decinfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files_src(DecodeInfo *decinfo);

Status open_decode_files_dec(DecodeInfo *decinfo);

/* check capacity */
Status check_decode_capacity(DecodeInfo *decinfo);

/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Get file size */
uint get_file_size(FILE *fptr);

/* Copy bmp image header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

void decode_string_to_image(char *str, int size, DecodeInfo *decinfo);

/* Store Magic String */
Status decode_magic_string(char *magic_string, DecodeInfo *decinfo);

Status decode_size_exten(DecodeInfo *decinfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(const char *file_extn, DecodeInfo *decinfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decinfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decinfo);

/* Decode function, which does the real encoding */
void decode_string_to_image(char *data, int size,DecodeInfo *decinfo);

/* Decode a byte into LSB of image data array */
void decode_byte_to_lsb(char *data, char *arr);

/* Copy remaining image bytes from src to stego image after encoding */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

void decode_int_to_lsb(int *data,DecodeInfo *decinfo);
#endif
