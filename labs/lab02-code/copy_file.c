#include <stdio.h>

#define BUF_SIZE 4096

/*
 * Copy the contents of one file into another file
 *   source_file: Name of the source file to copy from
 *   dest_file: Name of the destination file to copy to
 * The destination file is overwritten if it already exists
 * Returns 0 on success and -1 on error
 */
int copy_file(const char *source_file, const char *dest_file) {
    // I think set buffer size to BUF_SIZE?
    char buffer[BUF_SIZE];

    // Open the source file for reading
    FILE *src = fopen(source_file, "rb");    // <-- rb for read binary should work for all files
    if (src == NULL) {
        perror("Failed to open source file");
        return -1;
    }

    // Open the destination file
    FILE *dst = fopen(dest_file, "wb");    // <-- wb for write binary should work for all files
    if (dst == NULL) {
        perror("Failed to open destination file");
        fclose(src);
        return -1;
    }

    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUF_SIZE, src)) > 0) {
        size_t bytesWritten = fwrite(buffer, 1, bytesRead, dst);
        if (bytesWritten < bytesRead) {
            perror("Error writing to destination file");
            fclose(src);
            fclose(dst);
            return -1;
        }
    }

    if (ferror(src)) {
        perror("Error reading from source file");
        fclose(src);
        fclose(dst);
        return -1;
    }

    // Close both source and destination files
    fclose(src);
    fclose(dst);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <source> <dest>\n", argv[0]);
        return 1;
    }

    // copy_file already prints out any errors
    if (copy_file(argv[1], argv[2]) != 0) {
        return 1;
    }
    return 0;
}
