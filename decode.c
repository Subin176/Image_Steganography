#include<stdio.h>
#include<string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

char F_name[100];

//read and validate file names
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //validate output image
    if(strstr(argv[2] , ".bmp"))
    {
        if(argv[2][0] != '.')
            decInfo->output_image_fname = argv[2];
        else
        {
            return e_failure;
        }
            
    }
    else
    {
        return e_failure;
    }
        

    //validate output data file
    if(argv[3] != NULL)
        decInfo->secret_output_fname = argv[3];
    else
        decInfo->secret_output_fname = "decoded_file";
    
    return e_success;    
}



//decoding
Status do_decoding(DecodeInfo *decInfo)
{
    printf("INFO :##  Decoding procedure started ##\n");
    printf("INFO : Opening required files\n");
    if(open_decode_files(decInfo->output_image_fname, decInfo) == e_success)
    {
        printf("INFO : Opened %s\n",decInfo->output_image_fname);
        if(skip_bmp_header(decInfo->fptr_output_image) == e_success)
        {
            printf("INFO : Decoding Magic String Signature\n");
            if(decode_and_verify_magic_string( decInfo) == e_success)
            {
                printf("INFO : Done\nINFO : Decoding Output file extension size\n");
                if(decode_secret_file_extn_size( decInfo) == e_success)
                {
                    printf("INFO : Done\nINFO : Decoding Output file extension\n");
                    if(decode_secret_file_extn( decInfo) == e_success)
                    {
                        printf("INFO : Done\n");
                        
                        if(open_decode_files(decInfo->secret_output_fname, decInfo) == e_success)
                        {
                            printf("INFO : Done. Opened all required file\nINFO : Decoding %s size\n",decInfo->secret_output_fname);
                            if(decode_secret_file_size(decInfo) == e_success)
                            {
                                printf("INFO : Done\nINFO : Decoding %s Data\n",decInfo->secret_output_fname);
                                if(decode_secret_file_data(decInfo) == e_success)
                                {
                                    printf("INFO : Done\n");
                                    return e_success;
                                }
                                else
                                {
                                    printf("INFO : Decoding data failed\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("Error  : Failed decoding secret file size\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("Error : File open failed\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Error : Failed extn decoding\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("Error : Decoding extn size failed\n");
                }
            }
            else
            {
                printf("Error : Magic string verification failed\n");
            }
        }
        else
        {
            printf("Error : Skipping header failed\n");
            return e_failure;
        }
    }
    else
    {
        printf("Error : File opening failed\n");
    }
}


Status open_decode_files(char *file_name, DecodeInfo *decInfo)
{
    //opening file
    if(strstr(file_name,".bmp"))
    {
        decInfo->fptr_output_image = fopen(file_name,"r");//opens bmp file

        if(decInfo->fptr_output_image == NULL)
        {
            perror("fopen");
            fprintf(stderr, "ERROR: Unable to open file %s\n", file_name);//error message
            return e_failure;
        }
    }
    else
    {
        if((strcmp(decInfo->secret_output_fname,"decoded_file.txt") == 0) || (strcmp(decInfo->secret_output_fname,"decoded_file.sh") == 0) || (strcmp(decInfo->secret_output_fname,"decoded_file.h") == 0) || (strcmp(decInfo->secret_output_fname,"decoded_file.c") == 0))
        {
            printf("INFO : Output file not mentioned. Creating %s\n",decInfo->secret_output_fname);
        }
        printf("INFO : Opening %s\n",decInfo->secret_output_fname);

        decInfo->fptr_output_secret = fopen(file_name,"w");//opens output file
        if(decInfo->fptr_output_secret == NULL)
        {
            perror("fopen");
            fprintf(stderr, "ERROR: Unable to open file %s\n", file_name);//error message
            return e_failure;
        }
        
    }
    return e_success;
}

//Skips bmp header
Status skip_bmp_header(FILE *fptr_output_image)
{
    rewind(fptr_output_image);
    fseek(fptr_output_image,54,SEEK_SET);
}


//decode and verify magic string
Status decode_and_verify_magic_string( DecodeInfo *decInfo)
{
    char arr[8];
    char str[3];
    int i = 0;
    for(i=0;i<2;i++)
    {
        fread(arr,1,8,decInfo->fptr_output_image);//read data from bmp file
        decode_byte_from_lsb(str+i, arr);
    }
    str[i] = '\0';
    
    if(strcmp(str,MAGIC_STRING) == 0)
        return e_success;
    else
        return e_failure;    
    //char m_str[10];
    //printf("Enter the magic string :");
    //scanf("%s",m_str);
    //if(strcmp(str,m_str) == 0)
    //    return e_success;
    //else
    //    return e_failure;    
}

//decode secret file extn size
Status decode_secret_file_extn_size( DecodeInfo *decInfo)
{
    char arr[32];
    fread(arr,1,32,decInfo->fptr_output_image);//read bytes from encoded image
    decInfo->extn_secret_file_size = 0;
    decode_int_from_lsb(&decInfo->extn_secret_file_size, arr);
        return e_success;    
}

//decode secret file extn
Status decode_secret_file_extn( DecodeInfo *decInfo)
{
    char arr[8];
    int i;
    for( i=0;i<decInfo->extn_secret_file_size;i++)
    {
        fread(arr,1,8,decInfo->fptr_output_image);//read bytes from encoded image
        decode_byte_from_lsb(&decInfo->extn_secret_file[i], arr);
    }
    decInfo->extn_secret_file[i] = '\0';

    i=0;
    while(decInfo->secret_output_fname[i])
    {
        if(decInfo->secret_output_fname[i] != '.')
        {
            F_name[i] = decInfo->secret_output_fname[i];
        }
        else
            break;
        i++;    
    }
    F_name[i] = '\0';

    strcat(F_name,decInfo->extn_secret_file);//add decoded extension to output file 
    decInfo->secret_output_fname = F_name;
    return e_success;
}

//decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char arr[32];
    fread(arr,1,32,decInfo->fptr_output_image);//read bytes from encoded image
    decInfo->size_secret_file = 0;
    decode_int_from_lsb(&decInfo->size_secret_file, arr);

    return e_success;
}

//decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char arr[8];
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        fread(arr,1,8,decInfo->fptr_output_image);//read bytes from encoded image
        decode_byte_from_lsb(&decInfo->secret_data[0], arr);
        fwrite(decInfo->secret_data,1,1,decInfo->fptr_output_secret);//write decoded data to output file
    }
    return e_success;
}

Status decode_byte_from_lsb(char *ch, char *image_buffer)
{
    *ch = 0;
    for(int i=7;i>=0;i--)
    {
        *ch = *ch | (((image_buffer[7-i]) & 1) << i);
    }

    return e_success;
}

Status decode_int_from_lsb(long *size, char *image_buffer)
{
    for(int i=31;i>=0;i--)
    {
        *size = *size | (((image_buffer[31-i]) & 1) << i);   
    }
    return e_success;
}