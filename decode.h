#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types



#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *output_image_fname;
    FILE *fptr_output_image;
    uint image_capacity;
    uint bits_per_pixel;
    //char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char *secret_output_fname;
    FILE *fptr_output_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    long extn_secret_file_size;
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;

    

} DecodeInfo;



/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(char *file_name, DecodeInfo *decInfo);


/* Skip bmp image header */
Status skip_bmp_header(FILE *fptr_output_image);

/* Store Magic String */
Status decode_and_verify_magic_string( DecodeInfo *decInfo);

/* Decode secret file extenstion size*/
Status decode_secret_file_extn_size( DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn( DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size( DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode function, which does the real encoding */
Status decode_int_from_lsb(long *size, char *image_buffer);//for int values (32 bytes)

/* Decode a byte into LSB of image data array */
Status decode_byte_from_lsb(char *ch, char *image_buffer);//8 bytes



#endif