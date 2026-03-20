#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc,char *argv[])
{
    if(argc<3)
    {
        printf("ERROR: Invalid arguments\n");
        printf("Usage: \n");
        printf("For encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("For decoding: ./a.out -d stego.bmp [output.txt]\n");
        return 0;
    }
    // To check operation type
    int res = check_operation_type(argv);
    if(res == e_encode)
    {
        printf("Selected encoding\n");
        EncodeInfo E1;
        if(read_and_validate_encode_args(argv,&E1) == e_success)
        {
            printf("INFO: Read and validate encode_args is success\n");
            if(do_encoding(&E1) == e_success)
            {
                printf("Encoding is success\n");
                //Closing all files
                fclose(E1.fptr_src_image);
                fclose(E1.fptr_secret);
                fclose(E1.fptr_stego_image);
            }
            else
            {
                printf("Failed to encode\n");
                return 0;
            }
        }
        else
        {
            printf("Error: Failed to read and validate encode_args\n");
            return 0;
        }
    }
    else if(res == e_decode)
    {
        printf("Selected decoding\n");
        DecodeInfo D1;
        if(read_and_validate_decode_args(argv,&D1) == e_success)
        {
            printf("INFO: Read and validate decode_args is success\n");
            if(do_decoding(&D1) == e_success)
            {
                printf("Decoding is success\n");
                //Close all files
                fclose(D1.fptr_stego_image);
                fclose(D1.fptr_output);
            }
            else
            {
                printf("Failed to decode\n");
                return 0;
            }
        }
        else
        {
            printf("Error: Failed to read and validate decode_args\n");
            return 0;
        }
    }
    else
    {
        printf("Invalid operation\n");
        printf("Usage: \n");
        printf("For encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("For decoding: ./a.out -d stego.bmp [output.txt]\n");
    }
    return 0;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
