#include "task3.h"

#define NUMBER_OF_BLOCKS 4

char** split_into_blocks_and_pad(void* studenti, size_t studenti_len) {
    char* STUD = (char*)studenti;

    size_t padded_size = ((studenti_len + 3) / 4) * 4;
    size_t block_len = padded_size / NUMBER_OF_BLOCKS;

    char** blocks = malloc(NUMBER_OF_BLOCKS * sizeof(char*));
    for (int i = 0; i < NUMBER_OF_BLOCKS; i++) {
        blocks[i] = malloc((block_len + 1) * sizeof(char));
        if (i < NUMBER_OF_BLOCKS - 1) {
            for (size_t j = 0; j < block_len; j++) {
                blocks[i][j] = STUD[i * block_len + j];
            }
        } else {
            for (size_t j = 0; j < studenti_len - (NUMBER_OF_BLOCKS - 1)
            * block_len; j++) {
                blocks[i][j] = STUD[i * block_len + j];
            }
            for (size_t j = studenti_len - (NUMBER_OF_BLOCKS - 1)
            * block_len; j < block_len; j++) {
                blocks[i][j] = 0;
            }
        }
    }

    return blocks;
}

char* XOR(void* block, size_t block_len, void* iv, size_t iv_len) {
    char* BLOCK = (char*)block;
    char* IV = (char*)iv;

    for (size_t i = 0; i < block_len; i++) {
        size_t index  = (size_t)(i % iv_len);
        BLOCK[i] = (char)(BLOCK[i] ^ (char)IV[i % iv_len]);
    }

    return BLOCK;
}

char* P_BOX(void* block, size_t block_len) {
    char* BLOCK = (char*)block;
    char* COPY = malloc(block_len * sizeof(char));

    for (size_t i = 0; i < block_len; i++) {
        COPY[i] = BLOCK[i];
    }

    for (size_t i = 0; i < block_len; i++) {
        BLOCK[i] = COPY[(i * (block_len - 1) + 2) % block_len];
    }

    free(COPY);
    return BLOCK;
}

void cripteaza_studenti(secretariat *secretariat, void *key, size_t key_len,
                        void *iv, size_t iv_len, char *cale_output) {
    // TODO(student): Cripteaza vectorul
    // secretariat->studenti si scrie rezultatul in fisierul cale_output
    // Separarea datelor in 4 blocuri de dimensiune fixa
    // si adaugare padding cu 0x00 unde este necesar

    for (int i = 0; i < secretariat->nr_studenti; i++) {
        for (size_t j = strlen(secretariat->studenti[i].nume);
        j < MAX_STUDENT_NAME; j++) {
            secretariat->studenti[i].nume[j] = 0;
        }
    }

    size_t studenti_len = secretariat->nr_studenti * sizeof(student);
    size_t padded_size = ((studenti_len + 3) / 4) * 4;
    size_t blockLength = padded_size / NUMBER_OF_BLOCKS;

    char** blocks = split_into_blocks_and_pad(secretariat->studenti,
    studenti_len);

    // Criptarea primului bloc folosind IV-ul
    // XOR intre primul bloc si
    // Initialization Vector (extins la dimensiunea blocului)
    blocks[0] = XOR(blocks[0], blockLength, iv, iv_len);

    // Aplicare S-box
    blocks[0] = XOR(blocks[0], blockLength, key, key_len);

    // P-box
    blocks[0] = P_BOX(blocks[0], blockLength);

    for (int i = 1; i < NUMBER_OF_BLOCKS; i++) {
        // XOR intre blocul curent si blocul precedent deja criptat
        blocks[i] = XOR(blocks[i], blockLength, blocks[i - 1], blockLength);

        // S-box
        blocks[i] = XOR(blocks[i], blockLength, key, key_len);

        // P-box
        blocks[i] = P_BOX(blocks[i], blockLength);
    }

    // Scrierea blocurilor criptate in fisier_output
    FILE* out = fopen(cale_output, "wb");

    for (int i = 0; i < NUMBER_OF_BLOCKS; i++) {
            fwrite(blocks[i], sizeof(char), blockLength, out);
    }

    fclose(out);
    for (int i = 0; i < NUMBER_OF_BLOCKS; i++) {
        free(blocks[i]);
    }
    free(blocks);
}
