#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Nasabah {
    char nama[100];
    int umur;
    double saldo;
};

void swap(struct Nasabah *a, struct Nasabah *b) {
    struct Nasabah temp = *a;
    *a = *b;
    *b = temp;
}

void sortUmurAsc(struct Nasabah nasabah[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (nasabah[j].umur > nasabah[j+1].umur) {
                swap(&nasabah[j], &nasabah[j+1]);
            }
        }
    }
}

void sortUmurDesc(struct Nasabah nasabah[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (nasabah[j].umur < nasabah[j+1].umur) {
                swap(&nasabah[j], &nasabah[j+1]);
            }
        }
    }
}

void sortSaldoAsc(struct Nasabah nasabah[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (nasabah[j].saldo > nasabah[j+1].saldo) {
                swap(&nasabah[j], &nasabah[j+1]);
            }
        }
    }
}

void sortSaldoDesc(struct Nasabah nasabah[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (nasabah[j].saldo < nasabah[j+1].saldo) {
                swap(&nasabah[j], &nasabah[j+1]);
            }
        }
    }
}

void sortNamaAsc(struct Nasabah nasabah[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (strcmp(nasabah[j].nama, nasabah[j+1].nama) > 0) {
                swap(&nasabah[j], &nasabah[j+1]);
            }
        }
    }
}

void sortNamaDesc(struct Nasabah nasabah[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (strcmp(nasabah[j].nama, nasabah[j+1].nama) < 0) {
                swap(&nasabah[j], &nasabah[j+1]);
            }
        }
    }
}

int main() {
    struct Nasabah nasabah[100];  
    int n = 0;  
    FILE *file = fopen("data_nasabah.csv", "r");  
    
    if (file == NULL) {
        printf("File tidak ditemukan!\n");
        return 1;
    }
    
    fscanf(file, "%*[^\n]\n");
    
    while (fscanf(file, "%[^;];%d;%lf", nasabah[n].nama, &nasabah[n].umur, &nasabah[n].saldo) == 3) {
        n++;
        if (n >= 100) break;
    }
    fclose(file);
    
    printf("Pilih jenis sorting:\n");
    printf("1. Urutkan berdasarkan umur (older -> younger)\n");
    printf("2. Urutkan berdasarkan umur (younger -> older)\n");
    printf("3. Urutkan berdasarkan saldo (terbesar -> terkecil)\n");
    printf("4. Urutkan berdasarkan saldo (terkecil -> terbesar)\n");
    printf("5. Urutkan berdasarkan nama (A -> Z)\n");
    printf("6. Urutkan berdasarkan nama (Z -> A)\n");
    printf("Masukkan pilihan (1-6): ");
    
    int pilihan;
    scanf("%d", &pilihan);
    
    switch (pilihan) {
        case 1:
            sortUmurDesc(nasabah, n);
            break;
        case 2:
            sortUmurAsc(nasabah, n);
            break;
        case 3:
            sortSaldoDesc(nasabah, n);
            break;
        case 4:
            sortSaldoAsc(nasabah, n);
            break;
        case 5:
            sortNamaAsc(nasabah, n);
            break;
        case 6:
            sortNamaDesc(nasabah, n);
            break;
        default:
            printf("Pilihan tidak valid!\n");
            return 1;
    }
    
    FILE *output = fopen("data_nasabah_sorted.csv", "w");
    
    fprintf(output, "nama;umur;saldo\n");
    for (int i = 0; i < n; i++) {
        fprintf(output, "%s;%d;%.0f\n", nasabah[i].nama, nasabah[i].umur, nasabah[i].saldo);
    }
    
    fclose(output);
    
    printf("Data disimpan ke data_nasabah_sorted.csv\n");
    return 0;
}
