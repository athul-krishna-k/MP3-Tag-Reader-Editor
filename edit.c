#include "mp3reader.h"

void edit_mp3(int argc, char *argv[])
{
    char *option = argv[2];
    char *new_text = argv[3];
    char *file_name = argv[4];

    FILE *fptr = fopen(file_name, "r+");
    if (!fptr) 
    {
        printf(RED "ERROR: Unable to open file\n\n" RESET);
        return;
    }

    char header[3];
    fread(header, 1, 3, fptr);

    if (strncmp(header, "ID3", 3) != 0)
    {
        printf(RED "ERROR: Not a valid ID3 file\n\n" RESET);
        fclose(fptr);
        return;
    }

    /* Move file pointer after ID3 header */
    fseek(fptr, 10, SEEK_SET);

    char frame_target[5] = {0};

    if (strcmp(option, "-t") == 0)
        strcpy(frame_target, "TIT2");
    else if (strcmp(option, "-a") == 0)
        strcpy(frame_target, "TPE1");
    else if (strcmp(option, "-A") == 0)
        strcpy(frame_target, "TALB");
    else if (strcmp(option, "-y") == 0)
        strcpy(frame_target, "TYER");
    else if (strcmp(option, "-m") == 0)
        strcpy(frame_target, "TCON");
    else if (strcmp(option, "-c") == 0)
        strcpy(frame_target, "COMM");
    else
    {
        printf(RED "ERROR: Invalid edit option\n\n" RESET);
        fclose(fptr);
        return;
    }

    while (1)
    {
        char frame_id[5] = {0};

        if (fread(frame_id, 1, 4, fptr) != 4)
            break;

        unsigned char size_arr[4];
        fread(size_arr, 1, 4, fptr);

        int frame_size =
            (size_arr[0] << 24) |
            (size_arr[1] << 16) |
            (size_arr[2] << 8) |
            size_arr[3];

        /* Skip frame flags */
        fseek(fptr, 2, SEEK_CUR);

        if (strcmp(frame_id, frame_target) == 0)
        {
            long frame_pos = ftell(fptr);

            if (strcmp(frame_target, "COMM") == 0)
                fseek(fptr, frame_pos + 4, SEEK_SET);
            else
                fseek(fptr, frame_pos + 1, SEEK_SET);

            int new_len = strlen(new_text);

            if (new_len > frame_size - 1)
                new_len = frame_size - 1;

            fwrite(new_text, 1, new_len, fptr);

            int remaining = frame_size - 1 - new_len;

            for (int i = 0; i < remaining; i++)
                fputc('\0', fptr);

            printf(GREEN " Tag updated successfully\n\n" RESET);

            fclose(fptr);
            view_mp3(file_name);
            return;
        }
        else
        {
            fseek(fptr, frame_size, SEEK_CUR);
        }
    }

    printf(RED "ERROR: Frame not found!\n\n" RESET);
    fclose(fptr);
}