#include "../include/overflows.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_CAPACITY 8
#define MAX_SAFE_RECURSION 500
#define MAX_SAFE_RAM_MB 512
#define MAX_SAFE_DISK_KB 10240

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static int simulate_stack_frames(int depth, int target_depth) {
    char frame_pad[64];
    frame_pad[0] = (char)(depth & 0xFF);
    if (depth >= target_depth) {
        return depth;
    }
    return simulate_stack_frames(depth + 1, target_depth);
}

void test_stack_list_overflow(int max_nodes_or_depth, char *report, size_t report_size) {
    if (max_nodes_or_depth < 0) max_nodes_or_depth = 0;

    int list_overflow = (max_nodes_or_depth > MAX_LIST_CAPACITY) ? 1 : 0;
    int actual_nodes = (max_nodes_or_depth > MAX_LIST_CAPACITY) ? MAX_LIST_CAPACITY : max_nodes_or_depth;

    Node *head = NULL;
    for (int i = actual_nodes - 1; i >= 0; i--) {
        Node *n = (Node *)malloc(sizeof(Node));
        if (n) {
            n->data = i + 1;
            n->next = head;
            head = n;
        }
    }
    while (head) {
        Node *tmp = head;
        head = head->next;
        free(tmp);
    }

    int stack_overflow = (max_nodes_or_depth > MAX_SAFE_RECURSION) ? 1 : 0;
    int sim_depth = max_nodes_or_depth > MAX_SAFE_RECURSION ? MAX_SAFE_RECURSION : max_nodes_or_depth;
    int reached = simulate_stack_frames(0, sim_depth);

    snprintf(
        report,
        report_size,
        "[4. LISTES ET PILES (STACK)]\r\n"
        "Capacite max liste fixe : %d noeuds | Demande : %d -> %s\r\n"
        "Profondeur pile testee   : %d frames (limite sure simulation: %d) -> %s\r\n"
        "Resultat simulation pile : atteint %d niveaux sans crash de l'interface.\r\n",
        MAX_LIST_CAPACITY,
        max_nodes_or_depth,
        list_overflow ? "DEPASSEMENT CAPACITE LISTE !" : "OK",
        max_nodes_or_depth,
        MAX_SAFE_RECURSION,
        stack_overflow ? "STACK OVERFLOW SIGNALE !" : "Pile stable",
        reached
    );
}

void test_ram_heap_overflow(size_t mb_to_allocate, char *report, size_t report_size) {
    int exceeded = (mb_to_allocate > MAX_SAFE_RAM_MB) ? 1 : 0;
    size_t target_mb = exceeded ? MAX_SAFE_RAM_MB : mb_to_allocate;

    size_t allocated_mb = 0;
    for (size_t i = 0; i < target_mb; i++) {
        size_t chunk_size = 1024 * 1024;
        unsigned char *block = (unsigned char *)malloc(chunk_size);
        if (!block) {
            snprintf(
                report,
                report_size,
                "[5A. MEMOIRE CENTRALE (RAM / HEAP)]\r\n"
                "Echec allocation apres %zu MB (SATURATION / MANQUE MEMOIRE) !\r\n",
                allocated_mb
            );
            return;
        }
        memset(block, 0xAA, chunk_size);
        allocated_mb++;
        free(block);
    }

    snprintf(
        report,
        report_size,
        "[5A. MEMOIRE CENTRALE (RAM / HEAP)]\r\n"
        "Taille demandee          : %zu MB (seuil securite GUI: %d MB)\r\n"
        "Bloc teste et libere     : %zu MB\r\n"
        "Alerte                   : %s\r\n",
        mb_to_allocate,
        MAX_SAFE_RAM_MB,
        allocated_mb,
        exceeded ? "DEPASSEMENT SEUIL RAM SIGNALE !" : "Allocation dans la limite"
    );
}

void test_storage_overflow(size_t kb_to_write, char *report, size_t report_size) {
    const char *filename = "test_storage_buffer.bin";
    int exceeded = (kb_to_write > MAX_SAFE_DISK_KB) ? 1 : 0;
    size_t target_kb = exceeded ? MAX_SAFE_DISK_KB : kb_to_write;

    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        snprintf(
            report,
            report_size,
            "[5B. DISQUE DUR / FLASH DISK]\r\n"
            "Erreur d'ouverture du fichier '%s' (espace disque plein ou permission).\r\n",
            filename
        );
        return;
    }

    unsigned char chunk[1024];
    memset(chunk, 'B', sizeof(chunk));

    size_t written_kb = 0;
    for (size_t i = 0; i < target_kb; i++) {
        if (fwrite(chunk, 1, sizeof(chunk), fp) != sizeof(chunk)) {
            fclose(fp);
            snprintf(
                report,
                report_size,
                "[5B. DISQUE DUR / FLASH DISK]\r\n"
                "Saturation disque / flash apres %zu KB !\r\n",
                written_kb
            );
            return;
        }
        written_kb++;
    }

    fclose(fp);

    snprintf(
        report,
        report_size,
        "[5B. DISQUE DUR / FLASH DISK]\r\n"
        "Fichier de test          : %s\r\n"
        "Volume demande           : %zu KB (seuil securite GUI: %d KB)\r\n"
        "Volume ecrit             : %zu KB\r\n"
        "Alerte                   : %s\r\n",
        filename,
        kb_to_write,
        MAX_SAFE_DISK_KB,
        written_kb,
        exceeded ? "DEPASSEMENT SEUIL STOCKAGE SIGNALE !" : "Ecriture normale"
    );
}
