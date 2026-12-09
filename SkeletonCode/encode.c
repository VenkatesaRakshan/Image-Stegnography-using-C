#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Function Definitions */

// Read the BMP dimensions and return the number of image bytes available for encoding.
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

// Open the source image, secret file, and destination image for the encoding operation.
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open source file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open secret file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open output image file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    return e_success;
}

// Validate the command-line filenames and store the selected paths and secret-file extension.
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char val[20];
    strcpy(val,argv[2]);
    if(strstr(val,".bmp")==NULL)
    return e_failure;
    char *ptr;
    strcpy(val,argv[3]);
    int index=0;
    int sizeofval=strlen(val);
    for(int i=0;i<sizeofval;i++){

        if(val[i]=='.'){
            index=sizeofval-i;
            ptr=val+i;
        }
    }
    if(index==0 && index==1)
    return e_failure;
    else{
        encInfo->secret_file_exten_size = index;
        strcpy(encInfo->extn_secret_file,ptr);
    }
    if(argv[4]!=NULL){
        strcpy(val,argv[4]);
        if(strstr(val,".bmp")!=NULL)
        encInfo->stego_image_fname = argv[4];
        else{
            printf("Error extension not found in argument 4\n");
            return e_failure;
        }
    }
    else{
        encInfo->stego_image_fname = "stego.bmp";
    }

    encInfo->src_image_fname=argv[2];
    encInfo->secret_fname=argv[3];
    printf("Validation is Succesful\n");
    return e_success;
}

// Compare the secret payload requirements with the source image's available capacity.
Status check_capacity(EncodeInfo *encInfo)
{
    fseek(encInfo->fptr_secret, 0, SEEK_END);

    encInfo->size_secret_file = ftell(encInfo->fptr_secret);

    rewind(encInfo->fptr_secret);

    int size_of_info = strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file;

    int image_size = get_image_size_for_bmp(encInfo->fptr_src_image);

    if(image_size > (size_of_info * 8))
    {
        printf("There is enough storage in the source image to store the data\n");
        return e_success;
    }

    return e_failure;
}

// Copy the BMP header unchanged so the encoded output remains a valid bitmap file.
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];

    fread(arr, 54, 1, fptr_src_image);
    fwrite(arr, 54, 1, fptr_dest_image);
    return e_success;
}

// Hide the project marker string in the source image to identify the encoded payload.
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    encode_string_to_image(magic_string, strlen(magic_string), encInfo);
    return e_success;
}

// Run the encoding steps in order, from opening files through copying the remaining image data.
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
    {
        printf("Error files cannot be opened");
        return e_failure;
    }
    else
    {
        printf("Success");
    }

    if(check_capacity(encInfo)==e_success)
    {
        rewind(encInfo->fptr_src_image);
        copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image);
        encode_magic_string(MAGIC_STRING, encInfo);
        printf("Magic string encoded successfully\n");
        encode_size_exten(encInfo);
        printf("Extension size encoded successfully\n");
        encode_secret_file_extn(encInfo->extn_secret_file, encInfo);
        printf("Extension encoded successfully\n");
        encode_secret_file_size(encInfo);
        printf("Secret file size is encoded successfully\n");
        encode_secret_file_data(encInfo);
        printf("The Secret data is encoded successfully\n");
        copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image);
        printf("Remaining data is copied to the output bmp image\n");
    }
    else{
        printf("Error Capacity reached Max");
        return e_failure;
    }
}

// Preserve all source-image bytes left after the hidden payload has been written.
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch,1,1,fptr_src)==1)
    {
        fwrite(&ch,1,1,fptr_dest);
    }

    return e_success;
}

// Read each secret-file byte and embed it in eight consecutive image bytes.
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char arr[8];
    rewind(encInfo->fptr_secret);
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        fread(&ch,1,1,encInfo->fptr_secret);
        fread(arr,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(ch,arr);
        fwrite(arr,8,1,encInfo->fptr_stego_image);
    }
}

// Store the secret file's byte count in the image so decoding knows how much data to read.
Status encode_secret_file_size(EncodeInfo *encInfo){
    encode_int_to_lsb(encInfo->size_secret_file,encInfo);
}


// Store the secret file extension's length before writing the extension itself.
Status encode_size_exten(EncodeInfo *encInfo){
    
    encode_int_to_lsb(encInfo->secret_file_exten_size,encInfo);
    
}

// Embed the secret file extension so the decoded payload can be saved with the right suffix.
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo){
    encode_string_to_image(encInfo->extn_secret_file,encInfo->secret_file_exten_size,encInfo);

}


// Hide each character of a string by writing its bits into successive image bytes.
void encode_string_to_image(char *str, int size, EncodeInfo *encInfo)
{
    for(int i=0;i<size;i++)
    {
        char arr[8];
        fread(arr, 8,1, encInfo->fptr_src_image);
        encode_byte_to_lsb(str[i],arr);
        fwrite(arr, 8, 1, encInfo->fptr_stego_image);
    }
}


// Replace the least significant bit of eight image bytes with the bits of one data byte.
void encode_byte_to_lsb(char data, char *arr)
{
    for(int i=0;i<8;i++)
    {
        char get = (data & 1<<i) >> i;
        arr[i] = arr[i] & (~1);
        arr[i] = arr[i] | get;
    }
}


// Write an integer's 32 bits into the least significant bits of 32 image bytes.
void encode_int_to_lsb(int data,EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr,32,1,encInfo->fptr_src_image);
    for(int i=0;i<32;i++)
    {
        char get = (data & 1<<i) >> i;
        arr[i]=arr[i] & (~1);
        arr[i]=arr[i] | get;
    }
    fwrite(arr,32,1,encInfo->fptr_stego_image);
}