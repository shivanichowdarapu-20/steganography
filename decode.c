#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Please pass correct .bmp file name\n");
        return e_failure;
    }
    if(argv[3] == NULL)
    {
        decInfo->output_fname = "decode.txt";
    }
    else
    {
        if(strstr(argv[3], ".txt") != NULL)
       {
           decInfo->output_fname = argv[3];
       }
       else
       {
           printf("ERROR: Output file should be .txt\n");
           return e_failure;
       }
    }
    return e_success;
}

Status open_files_decode(DecodeInfo *decInfo)
{
    // Stego Image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
    	return e_failure;
    }
    // Output file
     decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if(decInfo->fptr_output == NULL)
    {
        perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_fname);
    	return e_failure;
    }
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_buffer[2];
    char magic_string[3];
    //Making the file pointer of stego.bmp to point to 54th position
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);
    if(decode_data_from_image(2,decInfo->fptr_stego_image,magic_buffer) == e_success)
    {
        magic_string[0] = magic_buffer[0];
        magic_string[1] = magic_buffer[1];
        magic_string[2] = '\0';
        // Comparing with Magic String from common.h
        if(strcmp(magic_string, MAGIC_STRING) == 0)
        {
            printf("Decode Magic String is a success\n");
            return e_success;
        }
    }
    printf("Decode Magic String is a failure\n");
    return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    // Taking 32 bytes to data from stego.bmp
    // Fetching all the lsb and framing an integer
    if(decode_size_from_lsb(&(decInfo->extn_size), decInfo->fptr_stego_image) == e_success)
    {
        printf("Decoding Extn. size is a success: %d\n",decInfo->extn_size);
        return e_success;
    }
    printf("Decoding Extn. size is a failure\n");
    return e_failure;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char extn_buffer[decInfo->extn_size + 1];
    // Taking 8 bytes to data from stego.bmp
    // Fetching all the lsb and frame a char for 'extn_size' times
    if(decode_data_from_image(decInfo->extn_size,decInfo->fptr_stego_image,extn_buffer) == e_success)
    {
        extn_buffer[decInfo->extn_size] = '\0';
        strcpy(decInfo->extn_output_file,extn_buffer);
        printf("Decoding secret file extension is a success: %s\n",decInfo->extn_output_file);
        return e_success;
    }
    printf("Decoding secret file extension is a failure\n");
    return e_failure;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    // Taking 32 bytes to data from stego.bmp
    // Fetching all the lsb and framing an integer
    if(decode_size_from_lsb((int *)&(decInfo->size_output_file),decInfo->fptr_stego_image) == e_success)
    {
        printf("Decoding secret file size is a success: %ld\n",decInfo->size_output_file);
        return e_success;
    }
    printf("Decoding secret file size is a failure\n");
    return e_failure;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char data_buffer[decInfo->size_output_file];
    // Taking 8 bytes to data from stego.bmp
    // Fetching all the lsb and framing a char for 'size_output_file' times
    if(decode_data_from_image(decInfo->size_output_file,decInfo->fptr_stego_image,data_buffer) == e_success)
    {
        // writing each char to output .txt file
        fwrite(data_buffer,1,decInfo->size_output_file,decInfo->fptr_output);
        printf("Decoding secret file data is a success\n");
        return e_success;
    }
    printf("Decoding secret file data is a failure\n");
    return e_failure;
}

Status decode_data_from_image(int size,FILE *fptr_stego_image,char *data)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(image_buffer,8,1,fptr_stego_image);
        decode_byte_from_lsb(&data[i],image_buffer);
    }
    return e_success;
}

Status decode_byte_from_lsb(char *data,char *image_buffer)
{
    *data=0;
    for(int i=0;i<8;i++)
    {
        *data = *data | ((image_buffer[i] & 1) << i);
    }
    return e_success;
}

Status decode_size_from_lsb(int *size,FILE *fptr_stego_image)
{
    char image_buffer[32];
    *size = 0;
    fread(image_buffer,32,1,fptr_stego_image);
    for(int i=0;i<32;i++)
    {
        *size = *size | ((image_buffer[i] & 1) << i);
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_files_decode(decInfo) == e_success)
    {
        printf("Open files is a success\n");
        if(decode_magic_string(decInfo) == e_success)
        {
            if(decode_secret_file_extn_size(decInfo) == e_success)
            {
                if(decode_secret_file_extn(decInfo) == e_success)
               {
                   if(decode_secret_file_size(decInfo) == e_success)
                   {
                        if(decode_secret_file_data(decInfo) == e_success)
                        {
                            printf("Decoding is success\n");
                            return e_success;
                        }
                   }
               }
            }
        }
    }
    else
    {
        printf("Decoding is failure\n");
        return e_failure;
    }
}