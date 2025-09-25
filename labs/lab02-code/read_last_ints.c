#include <stdio.h>
#include <stdlib.h>

/*
 * Read the last integers from a binary file
 *   'num_ints': The number of integers to read
 *   'file_name': The name of the file to read from
 * Returns 0 on success and -1 on error
 */
int read_last_ints(const char *file_name, int num_ints) {
    // Open source file
    FILE *src =
        fopen(file_name, "rb");    // <-- again, rb for read binary to ensure it works for all files
    if (src == NULL) {             // Error handling (i.e., file not found)
        perror("Failed to open source file");
        return -1;
    }

    // Find the size of the file with SEEK_END
    if (fseek(src, 0, SEEK_END) != 0) {
        perror("Failed to seek in source file");
        fclose(src);
        return -1;
    }

    long file_size = ftell(src);
    if (file_size < 0) {
        perror("Failed to get file size");
        fclose(src);
        return -1;
    }

    // Maybe get total available integers in the file?
    long total_ints = file_size / (long) sizeof(int);

    // If no integers to read, just close file and return
    if (num_ints == 0) {
        fclose(src);
        return 0;
    }
    // Find the starting point to read the last num_ints integers
    long start_pos = (total_ints - num_ints) * (long) sizeof(int);
    if (fseek(src, start_pos, SEEK_SET) != 0) {
        perror("Failed to seek in source file");
        fclose(src);
        return -1;
    }

    // Read and print the last num_ints integers
    for (int i = 0; i < num_ints; i++) {
        int value;
        if (fread(&value, sizeof(int), 1, src) != 1) {
            perror("Error reading integer from file");
            fclose(src);
            return -1;
        }
        printf("%d\n", value);
    }

    // Close the source file
    fclose(src);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <file_name> <num_ints>\n", argv[0]);
        return 1;
    }

    const char *file_name = argv[1];
    int num_ints = atoi(argv[2]);
    if (read_last_ints(file_name, num_ints) != 0) {
        printf("Failed to read last %d ints from file %s\n", num_ints, file_name);
        return 1;
    }
    return 0;
}
