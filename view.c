#include "mp3reader.h"

void view_mp3(char *file_name)
{
    FILE *fptr = fopen(file_name, "r+");
    int comment_flag = 0;

    /* Check whether file opened successfully */
    if (fptr == NULL)
    {
        printf(RED "ERROR: Unable to open file : %s\n\n" RESET, file_name);
        return;
    }

    /* Read first 3 bytes to verify ID3 tag */
    char header[3];
    fread(header, 1, 3, fptr);

    if (strncmp(header, "ID3", 3) != 0)
    {
        printf(RED "ERROR: Not a valid ID3 file\n\n" RESET);
        fclose(fptr);
        return;
    }

    /* Read version information */
    unsigned char ver[2];
    fread(ver, 1, 2, fptr);

    if (ver[0] != 3)
    {
        printf(RED "ERROR: Unsupported ID3 version\n\n" RESET);
        fclose(fptr);
        return;
    }

    printf(BLUE "---- MP3 TAG DETAILS ----\n" RESET);

    /* Move file pointer to start of frames */
    fseek(fptr, 10, SEEK_SET);

    while (1)
    {
        char frame[5] = {0};

        /* Read frame identifier */
        if (fread(frame, 1, 4, fptr) != 4)
            break;

        unsigned char size_arr[4];
        fread(size_arr, 1, 4, fptr);

        int frame_size =
            (size_arr[0] << 24) |
            (size_arr[1] << 16) |
            (size_arr[2] << 8) |
            size_arr[3];

        /* Skip frame flag bytes */
        fseek(fptr, 2, SEEK_CUR);

        if (frame_size <= 0)
            break;

        char *data = malloc(frame_size + 1);
        fread(data, 1, frame_size, fptr);
        data[frame_size] = '\0';

        if (strcmp(frame, "TIT2") == 0)
            printf(WHITE "Title  : %s\n" RESET, data + 1);

        else if (strcmp(frame, "TPE1") == 0)
            printf(WHITE "Artist : %s\n" RESET, data + 1);

        else if (strcmp(frame, "TALB") == 0)
            printf(WHITE "Album  : %s\n" RESET, data + 1);

        else if (strcmp(frame, "TYER") == 0)
            printf(WHITE "Year   : %s\n" RESET, data + 1);

        else if (strcmp(frame, "TCON") == 0)
            printf(WHITE "Genre  : %s\n" RESET, data + 1);

        else if (strcmp(frame, "COMM") == 0)
        {
            if (strlen(data + 4) == 0)
                printf(WHITE "Comment : <Empty>\n\n" RESET);
            else
                printf(WHITE "Comment : %s\n\n" RESET, data + 4);

            comment_flag = 1;
        }

        free(data);
    }

    fclose(fptr);
}