
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100


typedef struct Song {
    char *title;
    char *artist;
    int duration;
    struct Song *next;
} Song;


Song *create_song(const char *title, const char *artist, int duration) {
    Song *new_song = (Song *)malloc(sizeof(Song));
    if (new_song == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    new_song->title = (char *)malloc(strlen(title) + 1);
    if (new_song->title == NULL) {
        perror("Memory allocation failed");
        free(new_song);
        exit(EXIT_FAILURE);
    }
    strcpy(new_song->title, title);

    new_song->artist = (char *)malloc(strlen(artist) + 1);
     if (new_song->artist == NULL) {
        perror("Memory allocation failed");
        free(new_song->title);
        free(new_song);
        exit(EXIT_FAILURE);
    }
    strcpy(new_song->artist, artist);


    new_song->duration = duration;
    new_song->next = NULL;
    return new_song;
}


void add_song(Song **head, const char *title, const char *artist, int duration) {
    Song *new_song = create_song(title, artist, duration);

    if (*head == NULL) {
        *head = new_song;
        return;
    }

    Song *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_song;
}


void display_playlist(Song *head) {
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    printf("Current Playlist:\n");
    int i = 1;
    while (head != NULL) {
        printf("%d. Title: %s, Artist: %s, Duration: %d seconds\n", i++, head->title, head->artist, head->duration);
        head = head->next;
    }
}


void play_next_song(Song **head) {
    if (*head == NULL) {
        printf("Playlist is empty. Cannot play.\n");
        return;
    }

    printf("Now playing: Title: %s, Artist: %s, Duration: %d seconds\n", (*head)->title, (*head)->artist, (*head)->duration);
    Song *temp = *head;
    *head = (*head)->next;
    free(temp->title);
    free(temp->artist);
    free(temp);


}


void remove_song(Song **head, int index) {
    if (*head == NULL) {
        printf("Playlist is empty. Cannot remove.\n");
        return;
    }

    if (index == 1) {
        Song *temp = *head;
        *head = (*head)->next;
        free(temp->title);
        free(temp->artist);
        free(temp);
        return;
    }

    Song *current = *head;
    Song *previous = NULL;
    int count = 1;

    while (current != NULL && count != index) {
        previous = current;
        current = current->next;
        count++;
    }

    if (current == NULL) {
        printf("Invalid song index.\n");
        return;
    }

    previous->next = current->next;
    free(current->title);
    free(current->artist);
    free(current);
}


void free_playlist(Song *head) {
    while (head != NULL) {
        Song *temp = head;
        head = head->next;
        free(temp->title);
        free(temp->artist);
        free(temp);
    }
}


int main() {
    Song *playlist = NULL;
    int choice;

    do {
        printf("\nMusic Player Menu:\n");
        printf("1. Add Song\n");
        printf("2. Display Playlist\n");
        printf("3. Play Next Song\n");
        printf("4. Remove Song\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char artist[MAX_ARTIST_LENGTH];
                int duration;

                printf("Enter song title: ");
                scanf(" %[^\n]s", title);
                printf("Enter artist: ");
                scanf(" %[^\n]s", artist);
                printf("Enter duration (in seconds): ");
                scanf("%d", &duration);

                add_song(&playlist, title, artist, duration);
                break;
            }
            case 2:
                display_playlist(playlist);
                break;
            case 3:
                play_next_song(&playlist);
                break;
            case 4: {
                int index;
                printf("Enter the index of the song to remove: ");
                scanf("%d", &index);
                remove_song(&playlist, index);
                break;
            }
            case 0:
                printf("Exiting music player.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    free_playlist(playlist);
    return 0;
}
