/*Name:ANUDEEP R
date:30/07/2025
project name:stegnography*/


#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "  Encoding: %s -e <source.bmp> <secret.txt> [output.bmp]\n", argv[0]);
        fprintf(stderr, "  Decoding: %s -d <stego.bmp> [output.txt]\n", argv[0]);
        return 1;
    }

    OperationType op_type = check_operation_type(argv);

    if (op_type == e_encode)
    {
        EncodeInfo encodeInfo;

        if (argc >= 4 && argc <= 5)
        {
            if (read_and_validate_encode_args(argv, &encodeInfo) == e_failure)
            {
                fprintf(stderr, "❌ Invalid encoding arguments.\n");
                return 1;
            }

            if (do_encoding(&encodeInfo) == e_success)
            {
                printf("✅ Encoding completed successfully.\n");
                return 0;
            }
            else
            {
                fprintf(stderr, "❌ Encoding failed.\n");
                return 1;
            }
        }
        else
        {
            fprintf(stderr, "Usage: %s -e <source.bmp> <secret.txt> [output.bmp]\n", argv[0]);
            return 1;
        }
    }
    else if (op_type == e_decode)
    {
        DecodeInfo decodeInfo;

        if (argc >= 3 && argc <= 4)
        {
            if (read_and_validate_decode_args(argv, &decodeInfo) == e_failure)
            {
                fprintf(stderr, "❌ Invalid decoding arguments.\n");
                return 1;
            }

            if (do_decoding(&decodeInfo) == e_success)
            {
                printf(" Decoding completed successfully. Output: %s\n", decodeInfo.secret_fname);
                return 0;
            }
            else
            {
                fprintf(stderr, "❌ Decoding failed.\n");
                return 1;
            }
        }
        else
        {
            fprintf(stderr, "Usage: %s -d <stego.bmp> [output.txt]\n", argv[0]);
            return 1;
        }
    }
    else
    {
        fprintf(stderr, "❌ Error: Unsupported operation. Use -e for encoding or -d for decoding.\n");
        return 1;
    }
}
