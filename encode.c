#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"



uint image_size;
uint total_size;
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
    

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    
    // Return image capacity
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
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    printf("INFO : Opened %s\n",encInfo->src_image_fname);
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling



    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    printf("INFO : Opened %s\n",encInfo->secret_fname);
    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("INFO : Opened %s\n",encInfo->stego_image_fname);
    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //validate src file
    if(strstr(argv[2],".bmp"))
    {
        char *str = strchr(argv[2],'.');
        if(strcmp(str,".bmp") == 0)
        {
            if(argv[2][0] != '.')
            {
                encInfo->src_image_fname = argv[2];
            }
            else
            {
                return e_failure;
            }
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }

    //validate secret file
    if(strstr(argv[3],".txt") || strstr(argv[3],".c") || strstr(argv[3],".h") || strstr(argv[3],".sh"))
    {
        char *str = strchr(argv[3], '.');

        if((strcmp(str,".txt")) || (strcmp(str,".c")) || (strcmp(str,".sh")) || (strcmp(str,".h")))
        {
            if(argv[3][0] != '.')
            {
                encInfo->secret_fname = argv[3];
            }    
            else
            {   
                return e_failure;
            }
        }
        else
        {
            return e_failure;
        }
    }
    else
    {        
        return e_failure;
    }    

    //validate output file
    if(argv[4] != NULL)
    {
        if(strstr(argv[4],".bmp"))
        {
            if(argv[4][0] != '.')
            {
                encInfo->stego_image_fname = argv[4];
            }
            else
                return e_failure;
        }
        else
        {
            
            return e_failure;
        }
    }    
    else
    {
        printf("INFO : Output File not mentioned. Creating steged_img.bmp as default\n");
        encInfo->stego_image_fname = "default.bmp";//if output file name not mentioned
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    printf("INFO : Opening reqiured files\n");
    if(open_files(encInfo) == e_success)//opening files
    {   
        printf("INFO : Done\nINFO : ## Encoding procedure started ##\n");
        if(check_capacity(encInfo) == e_success)//checks can the input file hold the secret data
        {
            printf("INFO : Done.    Found  OK\nINFO : Copying Image Header\n");
            if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)//to copy bmp header to output file
                {
                    printf("INFO : Done\nINFO : Encoding Magic String Signature\n");
                    if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)//Encoding magic string
                    {
                        printf("INFO : Done\nINFO : Encoding %s File Extension Size\n",encInfo->secret_fname);
                        if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)//encoding secret file extn size
                        {
                            printf("INFO : Done\nINFO : Encoding %s File Extension\n",encInfo->secret_fname);
                            if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)//encoding secret file extn
                            {
                                printf("INFO : Done\nINFO : Encoding %s File Size\n",encInfo->secret_fname);
                                if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)//encoding secret file size
                                {
                                    printf("INFO : Done\nINFO : Encoding %s File Data\n",encInfo->secret_fname);
                                    if(encode_secret_file_data(encInfo) == e_success)//encoding secret file data
                                    {
                                        printf("INFO : Done\nINFO : Copying Left Over Data\n");
                                        if( copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)//copy remaining data
                                        {
                                            printf("INFO : Done\n");
                                            return e_success;
                                        }
                                        else
                                        {
                                            printf("Error : Copying remaining data failed\n");
                                            return e_failure;
                                        }
                            
                                    }
                                    else
                                    {
                                        printf("Error : failed encoding secret file data\n");
                                        return e_failure;
                                    }    
                                }
                                else
                                {
                                    printf("Error : failed encoding secret file size\n");
                                    return e_failure;
                                }
                                    
                            }
                            else
                            {
                                printf("Error : failed encoding secret file extn\n");
                                return e_failure;
                            }
                                
                        }
                        else
                        {
                            printf("Error : failed encoding secret file extn size\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Error : failed encoding magic string\n");
                        return e_failure;
                    }    
                }
            else
            {
                printf("Error : failed copying bmp header\n");
                return e_failure;
            }   
        }
        else
        {
            printf("Error : failed check capacity\n");
            return e_failure;
        }
    }
    else
    {
        printf("Error : failed opening files\n");
        return e_failure;
    }
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    image_size = encInfo->image_capacity;

    char *ch = strchr(encInfo->secret_fname,'.');//Get the address of extension of secret file
    strcpy(encInfo->extn_secret_file , ch);//Storing secret file extension

    printf("INFO : Checking for %s size\n",encInfo->secret_fname);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);//Get secret file size
    total_size = ((strlen(MAGIC_STRING) + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file)*8) + 54;
    if(total_size != 0)
    {
        printf("INFO : Done. Not Empty\n");
    }
    
    
    printf("INFO : Checking for %s capacity to handle %s\n",encInfo->src_image_fname, encInfo->secret_fname);
    if( image_size > total_size )//checking capacity
        return e_success;
    else
        return e_failure;    
}

//To get the secret file size
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);//gets the offset to last position
    uint ret = ftell(fptr);//finds the offset positon
    return ret;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char str[54];
    rewind(fptr_src_image);//get offset to 0th position
    fread(str,1,54,fptr_src_image);//read the header from bmp file
    fwrite(str,1,54,fptr_dest_image);//write the bmp header to output file

    if( (ftell(fptr_src_image) == 54) && (ftell(fptr_dest_image) == 54) )
        return e_success;
    else    
        return e_failure;    
}

//Encoding magic string
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char arr[8];
    for(int i=0;i<strlen(magic_string);i++)
    {
        fread(arr,1,8,encInfo->fptr_src_image);//read 8 bytes from image ile
        encode_byte_to_lsb(magic_string[i], arr);
        fwrite(arr,1,8,encInfo->fptr_stego_image);//write encoded bytes to output file
    }

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))//comparing offset position of both files
        return e_success;
    else
        return e_failure;  
}


//encode byte to lsb
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=7;i>=0;i--)
    {
        image_buffer[7-i] = (image_buffer[7-i] & (~1)) | ((data >> i) & 1);
    }
    return e_success;    
}

//Encoding secret file extn size
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr,1,32,encInfo->fptr_src_image);//read 32 bytes of data from input file
    encode_int_to_image(size, arr);
    fwrite(arr,1,32,encInfo->fptr_stego_image);//writes encoded data to output file
    
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
        return e_success;
    else
        return e_failure;  
}

//encode int to image
Status encode_int_to_image(int size, char *image_buffer)
{
    char bit_data;
    for(int i=31;i>=0;i--)
    {
        bit_data = (size >> i) & 1;
        image_buffer[31-i] = image_buffer[31-i] & (~1);
        image_buffer[31-i] = image_buffer[31-i] | bit_data;
    }
    return e_success;   
}

//Encoding Secret file extension
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char arr[8];
    for(int i=0;i<strlen(file_extn);i++)
    {
        fread(arr,1,8,encInfo->fptr_src_image);//read 8 byte data 
        encode_byte_to_lsb(file_extn[i], arr);
        fwrite(arr,1,8,encInfo->fptr_stego_image);//write the encoded data to output file
    }
    
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
        return e_success;
    else
        return e_failure;  
}

//Encoding secret file size
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr,1,32,encInfo->fptr_src_image);//read 32 byte data from input file
    encode_int_to_image(file_size, arr);
    fwrite(arr,1,32,encInfo->fptr_stego_image);//write encoded data to file

    
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))//compares offset position 
        return e_success;
    else
        return e_failure;  
}

//Encoding Secret file data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);//offset at starting position
    char arr[8];
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        fread(encInfo->secret_data,1,1,encInfo->fptr_secret);
        fread(arr,1,8,encInfo->fptr_src_image);//read 8 byte data from input file
        encode_byte_to_lsb(encInfo->secret_data[0], arr);
        fwrite(arr,1,8,encInfo->fptr_stego_image);//write encoded data to file
    }

    
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
        return e_success;
    else
        return e_failure;  
}

//copy remaining bytes into output file
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    //copy remaining data one by one
    char str[1];
    while(fread(str,1,1,fptr_src))
    {
        fwrite(str,1,1,fptr_dest);
    }

    if(ftell(fptr_src) == ftell(fptr_dest))//checks offset position
        return e_success;
    else
        return e_failure;    
}


