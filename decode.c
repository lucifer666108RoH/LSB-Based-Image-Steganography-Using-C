/*Name:ANUDEEP R
date:30/07/2025
project name:stegnography*/


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "decode.h"
#include "common.h"
#include "types.h"

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "❌ ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status skip_bmp_header(FILE *fp)
{
    fseek(fp, BMP_HEADER_SIZE, SEEK_SET);
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (argv[2] == NULL || strstr(argv[2], ".bmp") == NULL)
    {
        fprintf(stderr, "❌ ERROR: Source file must be a .bmp file\n");
        return e_failure;
    }
    decInfo->stego_image_fname = strdup(argv[2]);

    if (argv[3])
    {
        // Reject if file name contains an extension
        if (strchr(argv[3], '.') != NULL)
        {
            fprintf(stderr, "Error: Source file should not contain any extension\n");
            return e_failure;
        }

        strcpy(decInfo->secret_fname, argv[3]);
    }
    else
    {
        decInfo->secret_fname[0] = '\0';
    }

    return e_success;
}

Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = (ch << 1) | (image_buffer[i] & 1);
    }
    *data = ch;
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[8], ch;
    char decoded_magic[MAGIC_STRING_LENGTH + 1];

    for (int i = 0; i < MAGIC_STRING_LENGTH; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_byte_from_lsb(&ch, buffer);
        decoded_magic[i] = ch;
    }
    decoded_magic[MAGIC_STRING_LENGTH] = '\0';

    if (strcmp(decoded_magic, MAGIC_STRING) == 0)
        return e_success;
    else
        return e_failure;
}

Status decode_int_from_lsb(int *data, unsigned char *image_buffer)
{
    int value = 0;
    for (int i = 0; i < 32; i++)
    {
        value = (value << 1) | (image_buffer[i] & 1);
    }
    *data = value;
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    unsigned char buffer[32];
    int extn_size;

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_int_from_lsb(&extn_size, buffer);

    if (extn_size <= 0 || extn_size >= MAX_SECRET_FILE_EXTN)
    {
        fprintf(stderr, "❌ ERROR: Invalid extension size: %d\n", extn_size);
        return e_failure;
    }

    for (int i = 0; i < extn_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_byte_from_lsb(&decInfo->extn_secret_file[i], buffer);
    }
    decInfo->extn_secret_file[extn_size] = '\0';

    if (strlen(decInfo->secret_fname) == 0)
    {
        strcpy(decInfo->secret_fname, "decoded");
        strcat(decInfo->secret_fname, decInfo->extn_secret_file);
        printf("📁 Output file not specified. Using default: %s\n", decInfo->secret_fname);
    }
    else
    {
        strcat(decInfo->secret_fname, decInfo->extn_secret_file);
    }

    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
    if (decInfo->fptr_secret == NULL)
    {
        fprintf(stderr, "❌ ERROR: Could not open %s for writing\n", decInfo->secret_fname);
        return e_failure;
    }

    printf("✅ Output file opened: %s\n", decInfo->secret_fname);
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_int_from_lsb(&decInfo->size_secret_file, (unsigned char *)buffer);
    printf("📦 Decoded secret file size: %d bytes\n", decInfo->size_secret_file);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch, buffer[8];
    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_byte_from_lsb(&ch, buffer);
        fwrite(&ch, 1, 1, decInfo->fptr_secret);
    }
    printf("✅ Secret file data successfully written to: %s\n", decInfo->secret_fname);
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    printf("\n🔍 === Decoding Procedure Started ===\n");

    // Step 1: Open stego image
    printf("🔧 Opening stego image: %s\n", decInfo->stego_image_fname);
    if (open_decode_files(decInfo) == e_failure)
    {
        fprintf(stderr, "❌ Failed to open files.\n");
        return e_failure;
    }

    // Step 2: Skip header
    skip_bmp_header(decInfo->fptr_stego_image);

    // Step 3: Decode magic string
    printf("🔑 Decoding magic string...\n");
    if (decode_magic_string(decInfo) == e_failure)
    {
        fprintf(stderr, "❌ Magic string mismatch.\n");
        return e_failure;
    }
    printf("✅ Magic string verified\n");

    // Step 4: Decode extension
    printf("📂 Decoding file extension...\n");
    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        fprintf(stderr, "❌ Failed to decode extension.\n");
        return e_failure;
    }

    // Step 5: Decode file size
    printf("📐 Decoding secret file size...\n");
    if (decode_secret_file_size(decInfo) == e_failure)
    {
        fprintf(stderr, "❌ Failed to decode file size.\n");
        return e_failure;
    }

    // Step 6: Decode file data
    printf("📥 Decoding secret data...\n");
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        fprintf(stderr, "❌ Failed to decode data.\n");
        return e_failure;
    }

    printf("🎉 Decoding completed successfully!\n");
    return e_success;
}
