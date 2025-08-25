#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <ctype.h>

#define BLOCK_SIZE 1024
#define INODE_SIZE 32
#define DIR_ENTRY_SIZE 16

// Global file descriptor for the mounted disk image
int disk_fd = -1;

// Superblock structure for Minix filesystem
struct super_block {
    unsigned short inode_count;
    unsigned short zone_count;
    unsigned short imap_block_count;
    unsigned short zmap_block_count;
    unsigned short first_data_zone;
    unsigned short log_zone_size;
    unsigned int max_file_size;
    unsigned short magic_number;
    unsigned short state;
    unsigned int zone_count_real;
};

// Inode structure for files and directories
struct inode {
    unsigned short mode;
    unsigned short user_id;
    unsigned int file_size;
    unsigned int last_modified_time;
    unsigned char group_id;
    unsigned char link_count;
    unsigned short zone_pointers[9];
};

// Directory entry structure
struct dir_entry {
    unsigned short inode;
    char name[14];
};

// Function to show available commands
void print_help() {
    printf("Commands available in this Minix file system console:\n");
    printf("help: Display this help message.\n");
    printf("minimount [image file]: Mount a local Minix disk image.\n");
    printf("miniumount: Unmount the currently mounted Minix disk.\n");
    printf("showsuper: Display information about the superblock.\n");
    printf("traverse [-l]: List files in the root directory with optional detailed information.\n");
    printf("showzone [zone number]: Show content of a specific zone.\n");
    printf("showfile [filename]: Show the content of a specific file in hexadecimal format.\n");
}

// Function to mount the Minix disk image
int mount_disk(const char *image_path) {
    if (access(image_path, F_OK) != 0) {
        printf("Error: File '%s' does not exist.\n", image_path);
        return -1;
    }

    disk_fd = open(image_path, O_RDONLY);
    if (disk_fd == -1) {
        perror("Error opening file");
        return -1;
    }
    printf("Successfully mounted disk: %s\n", image_path);
    return 0;
}

// Function to unmount the Minix disk image
void unmount_disk() {
    if (disk_fd != -1) {
        close(disk_fd);
        disk_fd = -1;
        printf("Disk successfully unmounted.\n");
    } else {
        printf("No disk currently mounted.\n");
    }
}

// Function to display superblock information
void show_superblock_info() {
    if (disk_fd == -1) {
        printf("Error: No disk mounted.\n");
        return;
    }

    struct super_block sb;
    lseek(disk_fd, BLOCK_SIZE, SEEK_SET);
    if (read(disk_fd, &sb, sizeof(sb)) != sizeof(sb)) {
        printf("Error reading superblock.\n");
        return;
    }

    printf("Superblock Information:\n");
    printf("number of Inodes: %d\n", sb.inode_count);
    printf("number of Zones: %d\n", sb.zone_count);
    printf("number of Imap_blocks: %d\n", sb.imap_block_count);
    printf("number of Zmap_blocks: %d\n", sb.zmap_block_count);
    printf("First data zone: %d\n", sb.first_data_zone);
    printf("Log zone size: %d\n", sb.log_zone_size);
    printf("Max size: %u\n", sb.max_file_size);
    printf("Magic number: 0x%04X\n", sb.magic_number);
    printf("State: %d\n", sb.state);
    printf("Zones: %d\n", sb.zone_count_real);
}

// Function to traverse the root directory and list files
// Function to format and print the last modification time of a file
void traverse_directory(int long_list) {
    if (disk_fd == -1) {
        printf("Error: No disk mounted.\n");
        return;
    }

    struct super_block sb;
    lseek(disk_fd, BLOCK_SIZE, SEEK_SET);
    if (read(disk_fd, &sb, sizeof(sb)) != sizeof(sb)) {
        printf("Error reading superblock.\n");
        return;
    }

    // Calculate the start of the inode table
    int inode_table_offset = BLOCK_SIZE * (2 + sb.imap_block_count + sb.zmap_block_count);
    int root_inode_offset = inode_table_offset;

    struct inode root_inode;
    lseek(disk_fd, root_inode_offset, SEEK_SET);
    if (read(disk_fd, &root_inode, sizeof(root_inode)) != sizeof(root_inode)) {
        printf("Error reading root inode.\n");
        return;
    }

    // Check if the inode is a directory
    if ((root_inode.mode & 0xF000) != 0x4000) {
        printf("Root inode is not a directory.\n");
        return;
    }

    char buffer[BLOCK_SIZE];
    for (int i = 0; i < 7 && root_inode.zone_pointers[i] != 0; i++) {
        lseek(disk_fd, root_inode.zone_pointers[i] * BLOCK_SIZE, SEEK_SET);
        if (read(disk_fd, buffer, BLOCK_SIZE) != BLOCK_SIZE) {
            printf("Error reading zone %d\n", root_inode.zone_pointers[i]);
            continue;
        }

        // Process directory entries
        for (int j = 0; j < BLOCK_SIZE; j += DIR_ENTRY_SIZE) {
            struct dir_entry *entry = (struct dir_entry *)(buffer + j);
            if (entry->inode == 0) continue;

            char name[15];
            strncpy(name, entry->name, 14);
            name[14] = '\0';

            if (long_list) {
                struct inode file_inode;
                int inode_offset = inode_table_offset + (entry->inode - 1) * INODE_SIZE;
                lseek(disk_fd, inode_offset, SEEK_SET);
                if (read(disk_fd, &file_inode, sizeof(file_inode)) != sizeof(file_inode)) {
                    printf("Error reading file inode.\n");
                    continue;
                }

                // Format the file mode
                char mode[11];
                snprintf(mode, sizeof(mode), "%c%c%c%c%c%c%c%c%c%c",
                    (file_inode.mode & 0xF000) == 0x4000 ? 'd' : '-',
                    file_inode.mode & 0x0100 ? 'r' : '-',
                    file_inode.mode & 0x0080 ? 'w' : '-',
                    file_inode.mode & 0x0040 ? 'x' : '-',
                    file_inode.mode & 0x0020 ? 'r' : '-',
                    file_inode.mode & 0x0010 ? 'w' : '-',
                    file_inode.mode & 0x0008 ? 'x' : '-',
                    file_inode.mode & 0x0004 ? 'r' : '-',
                    file_inode.mode & 0x0002 ? 'w' : '-',
                    file_inode.mode & 0x0001 ? 'x' : '-');

                // Format the modification time (cast to time_t)
                char time_buffer[20];
                time_t mod_time = (time_t)file_inode.last_modified_time;  // Cast to time_t
                strftime(time_buffer, sizeof(time_buffer), "%b %d %Y", localtime(&mod_time));

                printf("%s %4d %6d %s %s\n", mode, file_inode.link_count, file_inode.file_size, time_buffer, name);
            } else {
                printf("%s\n", name);
            }
        }
    }
}

// Function to display content of a zone
void show_zone_content(int zone) {
    if (disk_fd == -1) {
        printf("Error: No disk mounted.\n");
        return;
    }

    char buffer[BLOCK_SIZE];
    lseek(disk_fd, zone * BLOCK_SIZE, SEEK_SET);
    if (read(disk_fd, buffer, BLOCK_SIZE) != BLOCK_SIZE) {
        printf("Error reading zone %d\n", zone);
        return;
    }

    printf("Zone %d content:\n", zone);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", isprint(buffer[i]) ? buffer[i] : '.');
        if ((i + 1) % 16 == 0) printf("\n");
    }
}

// Function to display content of a file
void show_file_content(const char *filename) {
    if (disk_fd == -1) {
        printf("Error: No disk mounted.\n");
        return;
    }

    struct super_block sb;
    lseek(disk_fd, BLOCK_SIZE, SEEK_SET);
    if (read(disk_fd, &sb, sizeof(sb)) != sizeof(sb)) {
        printf("Error reading superblock.\n");
        return;
    }

    int inode_table_offset = BLOCK_SIZE * (2 + sb.imap_block_count + sb.zmap_block_count);
    struct inode root_inode;
    lseek(disk_fd, inode_table_offset, SEEK_SET);
    if (read(disk_fd, &root_inode, sizeof(root_inode)) != sizeof(root_inode)) {
        printf("Error reading root inode.\n");
        return;
    }

    char buffer[BLOCK_SIZE];
    for (int i = 0; i < 7 && root_inode.zone_pointers[i] != 0; i++) {
        lseek(disk_fd, root_inode.zone_pointers[i] * BLOCK_SIZE, SEEK_SET);
        if (read(disk_fd, buffer, BLOCK_SIZE) != BLOCK_SIZE) {
            printf("Error reading zone %d\n", root_inode.zone_pointers[i]);
            return;
        }

        for (int j = 0; j < BLOCK_SIZE; j += DIR_ENTRY_SIZE) {
            struct dir_entry *entry = (struct dir_entry *)(buffer + j);
            if (entry->inode == 0) continue;

            char name[15];
            strncpy(name, entry->name, 14);
            name[14] = '\0';

            if (strcmp(name, filename) == 0) {
                struct inode file_inode;
                int file_inode_offset = inode_table_offset + (entry->inode - 1) * INODE_SIZE;
                lseek(disk_fd, file_inode_offset, SEEK_SET);
                if (read(disk_fd, &file_inode, sizeof(file_inode)) != sizeof(file_inode)) {
                    printf("Error reading file inode.\n");
                    return;
                }

                char file_buffer[BLOCK_SIZE];
                printf("File content in hex:\n");
                for (int k = 0; k < 7 && file_inode.zone_pointers[k] != 0; k++) {
                    lseek(disk_fd, file_inode.zone_pointers[k] * BLOCK_SIZE, SEEK_SET);
                    if (read(disk_fd, file_buffer, BLOCK_SIZE) != BLOCK_SIZE) {
                        printf("Error reading file zone %d\n", file_inode.zone_pointers[k]);
                        return;
                    }

                    for (int l = 0; l < BLOCK_SIZE; l++) {
                        printf("%02x ", (unsigned char)file_buffer[l]);
                        if ((l + 1) % 16 == 0) printf("\n");
                    }
                }
                return;
            }
        }
    }

    printf("File not found: %s\n", filename);
}

// Main interactive console loop
int main() {
    char command_line[256];

    while (1) {
        printf("Minix: ");
        fgets(command_line, sizeof(command_line), stdin);

        char *command = strtok(command_line, " \n");
        char *arg = strtok(NULL, "\n");

        if (!command) continue;

        if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "minimount") == 0) {
            mount_disk(arg);
        } else if (strcmp(command, "miniumount") == 0) {
            unmount_disk();
        } else if (strcmp(command, "showsuper") == 0) {
            show_superblock_info();
        } else if (strcmp(command, "traverse") == 0) {
            traverse_directory(arg && strcmp(arg, "-l") == 0);
        } else if (strcmp(command, "showzone") == 0) {
            show_zone_content(atoi(arg));
        } else if (strcmp(command, "showfile") == 0) {
            show_file_content(arg);
        } else if (strcmp(command, "quit") == 0) {
            printf("Minix console has been closed successfully..");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}
