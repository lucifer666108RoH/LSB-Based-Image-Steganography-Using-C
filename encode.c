/*Name:ANUDEEP R
date:30/07/2025
project name:stegnography*/

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
 // argv[0] = program name
    // argv[1] = -e
    // argv[2] = input.bmp
    // argv[3] = secret.txt
    // argv[4] = optional output.bmp or NULL  105

#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"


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
OperationType check_operation_type(char *argv[])
{
    if (argv[1] == NULL)
    {
        return e_unsupported;
    }
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    if(strcmp(argv[1],"-d")==0)
    {
       return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    

    // Check argv[2]
    if (argv[2] == NULL || strstr(argv[2], ".bmp") == NULL)
    {
        fprintf(stderr, "Error: Source file must be a .bmp file\n");
        return e_failure;
    }
    encInfo->src_image_fname = strdup(argv[2]);

    // Check argv[3]
    if (argv[3] == NULL)
    {
        fprintf(stderr, "Error: Secret file not provided\n");
        return e_failure;
    }

    encInfo->secret_fname = strdup(argv[3]);

    // Extract and validate extension
    char *extn = strrchr(argv[3], '.');  // Get last '.' in filename
    if (extn == NULL)
    {
        fprintf(stderr, "Error: Secret file must have an extension (like .txt, .c, .sh)\n");
        return e_failure;
    }

    // Validate allowed extensions
    if (strcmp(extn, ".txt") != 0 && strcmp(extn, ".c") != 0 && strcmp(extn, ".sh") != 0)
    {
        fprintf(stderr, "Error: Unsupported file extension '%s'. Allowed: .txt, .c, .sh\n", extn);
        return e_failure;
    }

    // Copy extension to struct field safely
    strncpy(encInfo->extn_secret_file, extn, MAX_FILE_SUFFIX - 1);
    encInfo->extn_secret_file[MAX_FILE_SUFFIX- 1] = '\0';  // Ensure null-termination

   

    // Optional output image name
    if (argv[4] == NULL)
    {
        encInfo->stego_image_fname = strdup("stego.bmp");
        printf("INFO: Output File not mentioned. Creating stego_img.bmp as default\n");
    }
    else if (strstr(argv[4], ".bmp") != NULL)
    {
        encInfo->stego_image_fname = strdup(argv[4]);
    }
    else
    {
        fprintf(stderr, "Error: Output file must be a .bmp file\n");
        return e_failure;
    }

    return e_success;
}

uint get_file_size(FILE *fptr)
{
    uint file_size;
    long curr_pos = ftell(fptr); // Save the current position of the file pointer
    fseek(fptr, 0, SEEK_END); // Seek to the end of the file

    file_size = ftell(fptr);// Get the current position, which is the file size

    fseek(fptr, curr_pos, SEEK_SET); // Return to the original position

    return file_size;
}
Status check_capacity(EncodeInfo *encInfo)
{
    int total_size;

    // Calculate image capacity
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    

    // Calculate total size needed to store secret data
    total_size = (4 + strlen(MAGIC_STRING) + strlen(encInfo->extn_secret_file) +
                  4 + get_file_size(encInfo->fptr_secret)) * 8;

    total_size = total_size + 54; // Add BMP header

    // Check if image has enough capacity
    if (total_size > encInfo->image_capacity)
        return e_failure;
    else
    {
        
        return e_success;
    }
        
}


Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    rewind(fptr_src_image);
    
    //Read 54 bytes from the source image file 
    fread(buffer,54,1,fptr_src_image);
    fwrite(buffer,54,1,fptr_dest_image);
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int i,j = 7;
    char get;
    for(i =0 ;i < 8; i++)
    {
        get = (data &(1<<j))>>j;
        image_buffer[i]= (image_buffer[i]&~1)|get;
        j--;
        
    }
    return e_success;
}
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];
    int i;
    for(i =0 ;i < size; i++)
    {
        fread(buffer,8,1,fptr_src_image);
        encode_byte_to_lsb(data[i],buffer);
        fwrite(buffer,8,1,fptr_stego_image);
    }
    return e_success;
}
Status encode_magic_string(char *magic_string, FILE *src_image, FILE *stego_image)
{
    //Call data to  image
    return encode_data_to_image(magic_string, strlen(magic_string), src_image, stego_image);
}

Status encode_int_to_lsb(int data, char *image_buffer)
{
    int i,j = 31;
    char get;
    for(i =0 ;i < 32; i++)
    {
        get = (data &(1<<j))>>j;
        image_buffer[i]= (image_buffer[i]&~1)|get;
        j--;
        
    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int extn_len = strlen(file_extn);
    char image_buffer[32];
    
    // Encode extension length (4 bytes = 32 bits)
    fread(image_buffer, 32, 1, encInfo->fptr_src_image);
    encode_int_to_lsb(extn_len, image_buffer);
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);
    
    // Encode each extension character (8 bits)
    for (int i = 0; i < extn_len; i++)
    {
        fread(image_buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], image_buffer);
        fwrite(image_buffer, 8, 1, encInfo->fptr_stego_image);
    }

    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];

    // Read 32 bytes (1 bit each to store file size)
    fread(image_buffer, 32, 1, encInfo->fptr_src_image);

    // Encode file size into LSB of image buffer
    encode_int_to_lsb(file_size, image_buffer);

    // Write modified buffer to stego image
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char image_buffer[8];
    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        fread(image_buffer, 8, 1, encInfo->fptr_src_image);// Read 8 bytes from source image
        encode_byte_to_lsb(ch, image_buffer); // Encode 1 character into 8 bytes' LSBs
        fwrite(image_buffer, 8, 1, encInfo->fptr_stego_image);// Write modified buffer to stego image
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) > 0)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    printf("INFO: Opening required files\n");
    if (open_files(encInfo) == e_failure)
    {
        printf("ERROR: Unable to open files.\n");
        return e_failure;
    }
    else
    {
        printf("INFO: Opened %s\n", encInfo->src_image_fname);
        printf("INFO: Opened %s\n", encInfo->secret_fname);
        printf("INFO: Opened %s\n", encInfo->stego_image_fname);
        printf("INFO: Done\n");
    }

    printf("INFO: ## Encoding Procedure Started ##\n");

    // Check secret file size
    printf("INFO: Checking for %s size\n", encInfo->secret_fname);
    long secret_file_size = get_file_size(encInfo->fptr_secret);
    if (secret_file_size <= 0)
    {
        printf("ERROR: Secret file is empty or invalid.\n");
        return e_failure;
    }
    printf("INFO: Done. Not Empty\n");

    // Check image capacity
    printf("INFO: Checking for %s capacity to handle %s\n", encInfo->src_image_fname, encInfo->secret_fname);
    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Source image does not have enough capacity to hold the secret.\n");
        return e_failure;
    }
    else
    {
        printf("INFO: Done. Found OK\n");
    }

    // Copy BMP header
    printf("INFO: Copying Image Header\n");
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Copying BMP header failed.\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Encode magic string
    printf("INFO: Encoding Magic String Signature\n");
    if (encode_magic_string(MAGIC_STRING, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Encoding magic string failed.\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Encode file extension
    printf("INFO: Encoding %s File Extension\n", encInfo->secret_fname);
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("ERROR: Encoding file extension failed.\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Encode file size
    printf("INFO: Encoding %s File Size\n", encInfo->secret_fname);
    if (encode_secret_file_size(secret_file_size, encInfo) == e_failure)
    {
        printf("ERROR: Encoding file size failed.\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Encode secret file data
    printf("INFO: Encoding %s File Data\n", encInfo->secret_fname);
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("ERROR: Encoding secret file data failed.\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Copy remaining image data
    printf("INFO: Copying Left Over Data\n");
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Copying remaining image data failed.\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    return e_success;
}