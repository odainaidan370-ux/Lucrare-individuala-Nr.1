#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 5000
#define STR_LEN 100

typedef struct { char month[STR_LEN]; double rev; } MonthRev;
typedef struct { char name[STR_LEN]; double rev; } ProdRev;
typedef struct { char category[STR_LEN]; double rev; } CatRev;
typedef struct { char country[STR_LEN]; char city[STR_LEN]; double rev; } CountryCityRev;
typedef struct { char country[STR_LEN]; char best_city[STR_LEN]; double max_rev; } CountryMaxCity;
typedef struct { char subcat[STR_LEN]; char month[STR_LEN]; double rev; } SubcatMonthRev;

MonthRev m_revs[MAX_ENTRIES]; int m_count = 0;
ProdRev p_revs[MAX_ENTRIES]; int p_count = 0;
CatRev c_revs[MAX_ENTRIES]; int c_count = 0;
CountryCityRev cc_revs[MAX_ENTRIES]; int cc_count = 0;
CountryMaxCity cmc_revs[MAX_ENTRIES]; int cmc_count = 0;
SubcatMonthRev sm_revs[MAX_ENTRIES]; int sm_count = 0;

int cmp_month(const void* a, const void* b) {
    return strcmp(((MonthRev*)a)->month, ((MonthRev*)b)->month);
}
int cmp_prod(const void* a, const void* b) {
    double diff = ((ProdRev*)b)->rev - ((ProdRev*)a)->rev;
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}
int cmp_cat(const void* a, const void* b) {
    double diff = ((CatRev*)b)->rev - ((CatRev*)a)->rev;
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}

void add_month(const char* m, double r) {
    for(int i = 0; i < m_count; i++) {
        if(strcmp(m_revs[i].month, m) == 0) { m_revs[i].rev += r; return; }
    }
    if(m_count < MAX_ENTRIES) { strcpy(m_revs[m_count].month, m); m_revs[m_count].rev = r; m_count++; }
}

void add_prod(const char* n, double r) {
    for(int i = 0; i < p_count; i++) {
        if(strcmp(p_revs[i].name, n) == 0) { p_revs[i].rev += r; return; }
    }
    if(p_count < MAX_ENTRIES) { strcpy(p_revs[p_count].name, n); p_revs[p_count].rev = r; p_count++; }
}

void add_cat(const char* c, double r) {
    for(int i = 0; i < c_count; i++) {
        if(strcmp(c_revs[i].category, c) == 0) { c_revs[i].rev += r; return; }
    }
    if(c_count < MAX_ENTRIES) { strcpy(c_revs[c_count].category, c); c_revs[c_count].rev = r; c_count++; }
}

void add_country_city(const char* country, const char* city, double r) {
    for(int i = 0; i < cc_count; i++) {
        if(strcmp(cc_revs[i].country, country) == 0 && strcmp(cc_revs[i].city, city) == 0) {
            cc_revs[i].rev += r; return;
        }
    }
    if(cc_count < MAX_ENTRIES) { 
        strcpy(cc_revs[cc_count].country, country); 
        strcpy(cc_revs[cc_count].city, city); 
        cc_revs[cc_count].rev = r; cc_count++; 
    }
}

void add_subcat_month(const char* subcat, const char* month, double r) {
    for(int i = 0; i < sm_count; i++) {
        if(strcmp(sm_revs[i].subcat, subcat) == 0 && strcmp(sm_revs[i].month, month) == 0) {
            sm_revs[i].rev += r; return;
        }
    }
    if(sm_count < MAX_ENTRIES) {
        strcpy(sm_revs[sm_count].subcat, subcat);
        strcpy(sm_revs[sm_count].month, month);
        sm_revs[sm_count].rev = r; sm_count++;
    }
}

int main() {
    FILE *file = fopen("sales (1).csv", "r");
    if (!file) {
        printf("Eroare: Nu s-a putut deschide fisierul sales (1).csv\n");
        return 1;
    }

    char line[1024];
    if (!fgets(line, sizeof(line), file)) return 1;

    printf("Se proceseaza datele...\n\n");

    while (fgets(line, sizeof(line), file)) {
        char date[STR_LEN], id[STR_LEN], name[STR_LEN], cat[STR_LEN], subcat[STR_LEN], country[STR_LEN], city[STR_LEN];
        double price = 0.0;
        int qty = 0;

        if (sscanf(line, "%99[^,],%99[^,],%99[^,],%99[^,],%99[^,],%lf,%d,%99[^,],%99[^\r\n]", 
                   date, id, name, cat, subcat, &price, &qty, country, city) == 9) {
            
            double revenue = price * qty;
            
            char year_month[8];
            strncpy(year_month, date, 7);
            year_month[7] = '\0';

            add_month(year_month, revenue);
            add_prod(name, revenue);
            add_cat(cat, revenue);
            add_country_city(country, city, revenue);
            add_subcat_month(subcat, year_month, revenue);
        }
    }
    fclose(file);

    qsort(m_revs, m_count, sizeof(MonthRev), cmp_month);
    qsort(p_revs, p_count, sizeof(ProdRev), cmp_prod);
    qsort(c_revs, c_count, sizeof(CatRev), cmp_cat);

    for(int i = 0; i < cc_count; i++) {
        int found = 0;
        for(int j = 0; j < cmc_count; j++) {
            if(strcmp(cmc_revs[j].country, cc_revs[i].country) == 0) {
                found = 1;
                if(cc_revs[i].rev > cmc_revs[j].max_rev) {
                    cmc_revs[j].max_rev = cc_revs[i].rev;
                    strcpy(cmc_revs[j].best_city, cc_revs[i].city);
                }
                break;
            }
        }
        if(!found && cmc_count < MAX_ENTRIES) {
            strcpy(cmc_revs[cmc_count].country, cc_revs[i].country);
            strcpy(cmc_revs[cmc_count].best_city, cc_revs[i].city);
            cmc_revs[cmc_count].max_rev = cc_revs[i].rev;
            cmc_count++;
        }
    }

    printf("================= TABLOU DINAMIC DE VANZARI =================\n\n");

    printf("1. Venitul total pe luni (Primele 5 inregistrari cronologice):\n");
    printf("%-10s | %-15s\n", "Luna", "Venit Total");
    printf("---------------------------\n");
    for(int i = 0; i < (m_count < 5 ? m_count : 5); i++) {
        printf("%-10s | %.2f\n", m_revs[i].month, m_revs[i].rev);
    }
    printf("\n");

    printf("2. Top 5 produse dupa venit:\n");
    printf("%-20s | %-15s\n", "Produs", "Venit");
    printf("--------------------------------------\n");
    for(int i = 0; i < (p_count < 5 ? p_count : 5); i++) {
        printf("%-20s | %.2f\n", p_revs[i].name, p_revs[i].rev);
    }
    printf("\n");

    printf("3. Distributia vanzarilor pe categorii (Top 5):\n");
    printf("%-20s | %-15s\n", "Categorie", "Venit");
    printf("--------------------------------------\n");
    for(int i = 0; i < (c_count < 5 ? c_count : 5); i++) {
        printf("%-20s | %.2f\n", c_revs[i].category, c_revs[i].rev);
    }
    printf("\n");

    printf("4. Orasele cu cele mai mari vanzari pe tara (Top 5 Tari):\n");
    printf("%-25s | %-25s | %-15s\n", "Tara", "Oras de Top", "Venit Maxim");
    printf("----------------------------------------------------------------------\n");
    for(int i = 0; i < (cmc_count < 5 ? cmc_count : 5); i++) {
        printf("%-25s | %-25s | %.2f\n", cmc_revs[i].country, cmc_revs[i].best_city, cmc_revs[i].max_rev);
    }
    printf("\n");

    printf("5. Tendinte lunare subcategorii (Exemplu primele 5 combinatii gasite):\n");
    printf("%-20s | %-10s | %-15s\n", "Subcategorie", "Luna", "Venit");
    printf("--------------------------------------------------\n");
    for(int i = 0; i < (sm_count < 5 ? sm_count : 5); i++) {
        printf("%-20s | %-10s | %.2f\n", sm_revs[i].subcat, sm_revs[i].month, sm_revs[i].rev);
    }
    printf("=============================================================\n");

    return 0;
}