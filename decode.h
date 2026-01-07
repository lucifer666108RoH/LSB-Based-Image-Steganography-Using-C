#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user-defined types like Status and OperationType

#define MAX_SECRET_FILE_EXTN 8
#define MAX_SECRET_FILE_NAME 100
#define BMP_HEADER_SIZE 54
#define MAGIC_STRING_LENGTH 2

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output Secret File Info */
    char secret_fname[MAX_SECRET_FILE_NAME];
    FILE *fptr_secret;

    char extn_secret_file[MAX_SECRET_FILE_EXTN];
    int size_secret_file;

    

} DecodeInfo;

/* Function Prototypes */

/* Check and read decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Open required files for decoding */
Status open_decode_files(DecodeInfo *decInfo);

// Function to skip BMP header
Status skip_bmp_header(FILE *fp);

/* Perform decoding operation */
Status do_decoding(DecodeInfo *decInfo);

/* Decode magic string and validate */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode the extension size and extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode the size of the secret file */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode the secret file data and write to output */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte from 8 bytes using LSBs */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode an integer from 32 bytes of image LSBs */
Status decode_int_from_lsb(int *data,  unsigned char *image_buffer);

#endif // DECODE_H