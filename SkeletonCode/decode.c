#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include<stdlib.h>
#include "common.h"

//validate the argument to check if the it is bmp file or not
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decinfo)
{
    if(argv[2]==NULL)
    return e_failure;
    if(strstr(argv[2],".bmp")==NULL)
    return e_failure;

    decinfo->src_image_fname=argv[2];
    printf("Validation is Succesful\n");

    if (argv[3] != NULL)
    decinfo->output_fname = argv[3];
    else
    decinfo->output_fname = "decoded";
    return e_success;
}

//open that bmp file and verify wheather the file is opening or not
Status open_decode_files_src(DecodeInfo *decinfo)
{
    // Src Image file
    decinfo->fptr_src_image = fopen(decinfo->src_image_fname, "r");
    // Do Error handling
    if (decinfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open source file %s\n", decinfo->src_image_fname);

    	return e_failure;
    }

    return e_success;
}
//open that extension file and verify wheather the file is opening or not
Status open_decode_files_dec(DecodeInfo *decinfo){
    //open the file extension output comedy
    decinfo->fptr_secret = fopen(decinfo->output_fname, "wb");
    if (decinfo->fptr_secret == NULL)
    {
        //Do Error handling
        perror("fopen");
        return e_failure;
    }
    return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decinfo)
{
    //Created a character array to store the decoded magic string
    char decoded_magic[sizeof(MAGIC_STRING)];
    decode_string_to_image(decoded_magic, strlen(MAGIC_STRING), decinfo);
    decoded_magic[strlen(MAGIC_STRING)] = '\0';
    //compare with the magic string macro and magic string array if it matches proceed
    if (strcmp(decoded_magic, magic_string) == 0){
        printf("Magic string decoding successful\n");
        return e_success;
    }
    return e_failure;
}

Status decode_size_exten(DecodeInfo *decinfo)
{
    //to decode size of extension the lsb bytes must be converted to int
    decode_int_to_lsb(&decinfo->secret_file_exten_size, decinfo);
    printf("Extension size: %d\n",decinfo->secret_file_exten_size);
    return e_success;
}

Status decode_secret_file_extn(const char *file_extn, DecodeInfo *decinfo)
{
    decode_string_to_image(decinfo->extn_secret_file,decinfo->secret_file_exten_size, decinfo);
    decinfo->extn_secret_file[decinfo->secret_file_exten_size] = '\0';
    int len = strlen(decinfo->output_fname);
    char *ptr = strrchr(decinfo->output_fname, '.');
    
    if (ptr != NULL)
        len = ptr - decinfo->output_fname;
    
        char *temp = malloc(len + strlen(decinfo->extn_secret_file) + 1);
    
    strncpy(temp, decinfo->output_fname, len);
    
    temp[len] = '\0';
    strcat(temp, decinfo->extn_secret_file);
    decinfo->output_fname = temp;
    printf("Output file: %s\n", decinfo->output_fname);
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decinfo)
{
    //decode the secret file using lsb to int
    int size;
    decode_int_to_lsb(&size, decinfo);
    decinfo->size_secret_file = size;
    printf("Secret file size: %ld bytes\n",decinfo->size_secret_file);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decinfo)
{
    //decode the secret data and write it in decoded text file or decoded file
    char arr[8];
    char ch;
    for(long i=0;i<decinfo->size_secret_file;i++)
    {
        if (fread(arr, 1, 8, decinfo->fptr_src_image) != 8)
        return e_failure;
        decode_byte_to_lsb(&ch, arr);
        if (fwrite(&ch, 1, 1, decinfo->fptr_secret) != 1)
        return e_failure;
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decinfo)
{
    //main decoding function which calls seperate function which handles small decoding parts
    if (open_decode_files_src(decinfo) == e_failure)
    {
        return e_failure;
    }
    fseek(decinfo->fptr_src_image, 54, SEEK_SET);

    decode_magic_string(MAGIC_STRING, decinfo);
    decode_size_exten(decinfo);
    decode_secret_file_extn(NULL, decinfo);
    open_decode_files_dec(decinfo);
    decode_secret_file_size(decinfo);
    decode_secret_file_data(decinfo);
    return e_success;
}

void decode_byte_to_lsb(char *data, char *arr)
{
    //bytes are seperated from the lsb
    *data = 0;
    for(int i=0;i< 8;i++)
    {
        //mask the data 
        char bit=arr[i] & 1;
        *data |= bit << i;
    }
}

void decode_string_to_image(char *str, int size, DecodeInfo *decinfo)
{
    //decode string from the image
    char arr[8];
    for(int i=0;i<size;i++)
    {
        fread(arr,1,8,decinfo->fptr_src_image);
        //this function decode each string from lsb 
        decode_byte_to_lsb(&str[i], arr);
    }
}

void decode_int_to_lsb(int *data, DecodeInfo *decinfo)
{
    //decode the lsb byte to int
    char arr[32];
    fread(arr,1,32,decinfo->fptr_src_image);
    *data = 0;
    for (int i=0;i<32;i++)
    {
        int bit=arr[i] & 1;
        *data |= bit << i;
    }
}