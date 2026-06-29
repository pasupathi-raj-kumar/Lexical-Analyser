#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"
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
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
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

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp") != NULL && strcmp(strstr(argv[2],".bmp") , ".bmp") == 0)
    {
        encInfo -> src_image_fname = argv[2];
    }
    else
    {
        //error msg
        return e_failure;
    }

    if(strstr(argv[3],".txt") != NULL && strcmp(strstr(argv[3],".txt") , ".txt") == 0)
    {
        encInfo -> secret_fname = argv[3];
    }
    else
    {
        //error msg
        return e_failure;
    }
    if(argv[4] != NULL)
    {
        if(strstr(argv[4],".bmp") != NULL && strcmp(strstr(argv[4],".bmp") , ".bmp") == 0)
        {
            encInfo -> stego_image_fname = argv[4];
        }
        else
        {
            //error msg
            return e_failure;
        }

    }
    else
    {
        encInfo -> stego_image_fname = "default.bmp";
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    open_files(encInfo);
    check_capacity(encInfo);
    copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image);
    encode_magic_string(MAGIC_STRING,encInfo);
    encode_secret_file_extn(strstr(encInfo ->secret_fname,".txt"), encInfo);
    encode_secret_file_size(encInfo -> size_secret_file, encInfo);
    encode_secret_file_data(encInfo);
    copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image);

}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];//declare character array
    fseek(fptr_src_image,0,SEEK_SET);
    fread(arr,54,1,fptr_src_image);
    fwrite(arr,54,1,fptr_dest_image);
    
}
Status check_capacity(EncodeInfo *encInfo)
{
   encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); 
   
   encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);

   if(encInfo -> image_capacity > ( 54 +   (2 * 4 * 4 * 4 * encInfo -> size_secret_file ) * 8))
   {
    return e_success;
   }
   return e_failure;

}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image(magic_string,strlen(magic_string),encInfo -> fptr_src_image,encInfo ->fptr_stego_image);
}
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i = 0 ; i < size ; i++)
    {
        fread(arr,8,1,fptr_src_image);
        encode_byte_to_lsb(data[i],arr);
        fwrite(arr,8,1,fptr_stego_image);
    }
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0;i <= 7 ; i++)                      
    {
        image_buffer[i] = image_buffer[i] & (~1) | ((data >> (7-i)) & 1) ;
    }
}
Status encode_size_to_lsb(int data, char *image_buffer)
{  
    
    for(int i = 0;i <= 31 ; i++)
    {
        image_buffer[i] = image_buffer[i] & (~1) | ((data >> (31-i)) & 1) ;
    }
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int size;
    size = strlen(file_extn);
    char arr[32];
    fread(arr,32,1,encInfo -> fptr_src_image);
    encode_size_to_lsb(size, arr);
    fwrite(arr, 32, 1, encInfo -> fptr_stego_image);
    encode_data_to_image(file_extn, size, encInfo -> fptr_src_image, encInfo -> fptr_stego_image);

}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr,1,32,encInfo -> fptr_src_image);
    encode_size_to_lsb(file_size, arr);
    fwrite(arr, 32, 1, encInfo -> fptr_stego_image);
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
  char arr[ encInfo -> size_secret_file];
  fseek(encInfo -> fptr_secret, 0, SEEK_SET);
  fread(arr, 1, encInfo -> size_secret_file, encInfo -> fptr_secret);
  encode_data_to_image(arr, encInfo -> size_secret_file, encInfo-> fptr_src_image, encInfo-> fptr_stego_image);

}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
   while(fread(&ch, 1, 1,  fptr_src) > 0)
   {
    fwrite(&ch, 1, 1, fptr_dest);
   }
} 