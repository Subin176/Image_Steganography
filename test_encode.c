#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

//check for operation type
OperationType check_operation_type(char *argv[])
{
    if((strcmp(argv[1],"-e")) == 0)//for encoding
        return e_encode;
    else if((strcmp(argv[1],"-d")) == 0)//for decoding
        return e_decode;
    else
        return  e_unsupported;         
}


int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    if(argc >=2)
    {
        int ret = check_operation_type(argv);
        if(ret == e_encode)
        {
            //
            if(argc >= 4)
            {
                if(read_and_validate_encode_args(argv,&encInfo) == 0)
                {
                    if(do_encoding(&encInfo) == e_success)
                    {
                        printf("INFO : ## Encoding successfull ##\n");
                    }
                    else
                        printf("INFO : ## Encoding failed ##\n");
                }    
                else
                {
                    printf("%s : Encoding : %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
                    return 1;
                }    
            }
            else
            {
                printf("%s : Encoding : %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
                return 1;
            }
            
        }
        else if(ret == e_decode)
        {
            //decoding
            if(argc >= 3)
            {
                DecodeInfo decInfo;
                if(read_and_validate_decode_args( argv, &decInfo) == e_success)
                {
                    if( do_decoding(&decInfo) == e_success)
                        printf("INFO : ## Decoding Successfull ##\n");
                }
                else
                {
                    printf("%s : Decoding : %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
                    return 0;
                }
            }
            else
            {
                printf("%s : Decoding : %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
                return 1;
            }
        }
        else
        {
            //error msg
            printf("%s : Encoding : %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
            printf("%s : Decoding : %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
        }
    }
    else
    {
        //error msg
        printf("%s : Encoding : %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
        printf("%s : Decoding : %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
    }

    
    return 0;
}
