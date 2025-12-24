#include "tp_sfsd.h"

/* ==================== GLOBAL VARIABLES DEFINITION ==================== */

LNOF fich1;
indexp ind1;
index2 ind2;
index3 ind3;
index4 ind4;
index5 ind5;

/* Cost counters initialization */
int C2e = 0, C2l = 0;
int C31 = 0, C32 = 0, C33 = 0, C34 = 0, C35 = 0, C36 = 0;
int C41 = 0, C42 = 0, C43 = 0, C44 = 0, C5 = 0;

/* ==================== LNOF FILE OPERATIONS ==================== */

void openLNOF(LNOF *fichier, char nom_fich[30], char mode) {
    fichier->en_tete = (Theader*)malloc(sizeof(Theader));
    if (fichier->en_tete == NULL) {
        printf("Erreur malloc en_tete\n");
        exit(EXIT_FAILURE);
    }

    if (mode == 'n' || mode == 'N') {
        fichier->f = fopen(nom_fich, "wb+");
        if (fichier->f == NULL) {
            printf("Erreur d'ouverture du fichier %s\n", nom_fich);
            exit(EXIT_FAILURE);
        }

        fichier->en_tete->num_Btete = -1;
        fichier->en_tete->nb_enreg  = 0;
        fichier->en_tete->nb_bloc   = -1;

        fwrite(fichier->en_tete, sizeof(Theader), 1, fichier->f);
    }
    else if (mode == 'a' || mode == 'A') {
        fichier->f = fopen(nom_fich, "rb+");
        if (fichier->f == NULL) {
            printf("\n\t\t<<Le fichier n'existe pas...>>\n");
            free(fichier->en_tete);
            fichier->en_tete = NULL;
        } else {
            fread(fichier->en_tete, sizeof(Theader), 1, fichier->f);
        }
    }
    else {
        printf("Mode errone.\n");
    }
}

void closeLNOF(LNOF *fichier) {
    if (fichier->f == NULL || fichier->en_tete == NULL) return;

    rewind(fichier->f);
    fwrite(fichier->en_tete, sizeof(Theader), 1, fichier->f);
    fclose(fichier->f);
    free(fichier->en_tete);
    fichier->f = NULL;
    fichier->en_tete = NULL;
}

void w_block(LNOF *fichier, int i, TBloc *buf) {
    rewind(fichier->f);
    fseek(fichier->f, sizeof(Theader) + i * sizeof(TBloc), SEEK_SET);
    fwrite(buf, sizeof(TBloc), 1, fichier->f);
    C2e++;
}

void r_block(LNOF *fichier, int i, TBloc *buf) {
    rewind(fichier->f);
    fseek(fichier->f, sizeof(Theader) + i * sizeof(TBloc), SEEK_SET);
    fread(buf, sizeof(TBloc), 1, fichier->f);
    C2l++;
}

void seth(LNOF *fichier, int num_caract, int val) {
    switch (num_caract) {
        case 1: fichier->en_tete->num_Btete = val; break;
        case 2: fichier->en_tete->nb_enreg  = val; break;
        case 3: fichier->en_tete->nb_bloc   = val; break;
        default: printf("\n\t\t<<Le numero errone>>\n");
    }
}

int geth(LNOF *fichier, int num_caract) {
    int val = -1;
    switch (num_caract) {
        case 1: val = fichier->en_tete->num_Btete; break;
        case 2: val = fichier->en_tete->nb_enreg;  break;
        case 3: val = fichier->en_tete->nb_bloc;   break;
        default: printf("\n\t\t<<Le numero errone>>\n");
    }
    return val;
}

void alloc_bloc(TBloc *buf) {
    buf->suiv = -1;
    buf->Nb   = 0;
    for (int i = 0; i < MAX; ++i) {
        buf->t[i].student_id = -1;
    }
}

void display_header(LNOF *fichier) {
    if (fichier->f == NULL || fichier->en_tete == NULL) {
        printf("File not opened.\n");
        return;
    }
    
    printf("\n=== FILE HEADER ===\n");
    printf("Header block number: %d\n", geth(fichier, 1));
    printf("Total records: %d\n", geth(fichier, 2));
    printf("Last block index: %d\n", geth(fichier, 3));
    printf("Block reads (C2l): %d\n", C2l);
    printf("Block writes (C2e): %d\n", C2e);
    printf("===================\n");
}

void display_block_content(int block_num) {
    if (fich1.f == NULL || fich1.en_tete == NULL) {
        printf("File not opened.\n");
        return;
    }
    
    int last_block = geth(&fich1, 3);
    if (block_num < 0 || block_num > last_block) {
        printf("Invalid block number. Valid range: 0 to %d\n", last_block);
        return;
    }
    
    TBloc buf;
    r_block(&fich1, block_num, &buf);
    
    printf("\n=== BLOCK %d ===\n", block_num);
    printf("Number of records: %d\n", buf.Nb);
    printf("Next block pointer: %d\n", buf.suiv);
    printf("Records:\n");
    
    for (int i = 0; i < buf.Nb; i++) {
        Student s = buf.t[i];
        printf("  [%2d] ID: %d | %s %s | Year: %d | Spec: %s\n",
               i+1, s.student_id, s.family_name, s.first_name,
               s.year_study, s.speciality);
    }
    printf("================\n");
}

void display_entire_file(LNOF *fichier) {
    if (fichier->f == NULL || fichier->en_tete == NULL) {
        printf("\n[FICHIER] Fichier non ouvert.\n");
        return;
    }

    int nb_bloc = geth(fichier, 3);
    if (nb_bloc == -1) {
        printf("\n[FICHIER] Fichier vide.\n");
        return;
    }

    TBloc buf;
    printf("\n=== ENTIRE FILE CONTENT ===\n");
    printf("Total records: %d, Last block index: %d\n",
           geth(fichier, 2), nb_bloc);

    for (int i = 0; i <= nb_bloc; i++) {
        r_block(fichier, i, &buf);
        printf("\n[Block %d] Records=%d, Next=%d\n", i, buf.Nb, buf.suiv);
        for (int j = 0; j < buf.Nb; j++) {
            Student s = buf.t[j];
            printf("  (%2d) ID: %d | %s %s | %02d/%02d/%04d | %s | Y:%d | Res:%d\n",
                   j + 1, s.student_id, s.family_name, s.first_name,
                   s.birth.day, s.birth.month, s.birth.year,
                   s.speciality, s.year_study, s.resident_uc);
        }
    }
    printf("=== END OF FILE ===\n");
}

int get_last_block_index(LNOF *fichier) {
    return geth(fichier, 3);
}

int get_total_records(LNOF *fichier) {
    return geth(fichier, 2);
}

/* ==================== INDEX OPERATIONS ==================== */

void init_indexes() {
    ind1.ne = 0;
    
    for (int i = 0; i < 8; i++) ind2.ne[i] = 0;
    for (int i = 0; i < 6; i++) ind3.ne[i] = 0;
    for (int i = 0; i < 3; i++) ind4.ne[i] = 0;
    for (int i = 0; i < 5; i++) ind5.ne[i] = 0;
}

int get_blood_type_index(char *blood_type) {
    if (strcmp(blood_type, "O+") == 0) return 0;
    if (strcmp(blood_type, "A+") == 0) return 1;
    if (strcmp(blood_type, "B+") == 0) return 2;
    if (strcmp(blood_type, "O-") == 0) return 3;
    if (strcmp(blood_type, "A-") == 0) return 4;
    if (strcmp(blood_type, "AB+") == 0) return 5;
    if (strcmp(blood_type, "B-") == 0) return 6;
    if (strcmp(blood_type, "AB-") == 0) return 7;
    return -1;
}

int get_specialty_index(char *speciality) {
    if (strcmp(speciality, "CPI") == 0) return 0;
    if (strcmp(speciality, "SOC") == 0) return 1;
    if (strcmp(speciality, "SIT") == 0) return 2;
    if (strcmp(speciality, "SIQ") == 0) return 3;
    if (strcmp(speciality, "SIL") == 0) return 4;
    if (strcmp(speciality, "SID") == 0) return 5;
    return -1;
}

void add_to_main_index(Student s, int nbl, int nbd) {
    int mkey = s.student_id;
    
    if (ind1.ne >= MAX_INDEX) {
        printf("Main index full!\n");
        return;
    }
    
    // Insert in sorted order
    int i = ind1.ne - 1;
    while (i >= 0 && ind1.tab[i].cle > mkey) {
        ind1.tab[i + 1] = ind1.tab[i];
        i--;
    }
    
    ind1.tab[i + 1].cle = mkey;
    ind1.tab[i + 1].nb = nbl;
    ind1.tab[i + 1].dep = nbd;
    ind1.ne++;
}

void add_to_blood_index(Student s, int nbl, int nbd) {
    if (s.resident_uc != 1) return;
    
    int idx = get_blood_type_index(s.blood_type);
    if (idx != -1) {
        int pos = ind2.ne[idx];
        if (pos < MAX_INDEX) {
            ind2.tab[idx][pos].cle = s.student_id;
            ind2.tab[idx][pos].nb = nbl;
            ind2.tab[idx][pos].dep = nbd;
            ind2.ne[idx]++;
        }
    }
}

void add_to_specialty_index(Student s, int nbl, int nbd) {
    int idx = get_specialty_index(s.speciality);
    if (idx != -1) {
        int pos = ind3.ne[idx];
        if (pos < MAX_INDEX) {
            ind3.tab[idx][pos].cle = s.student_id;
            ind3.tab[idx][pos].nb = nbl;
            ind3.tab[idx][pos].dep = nbd;
            ind3.ne[idx]++;
        }
    }
}

void add_to_birth_year_index(Student s, int nbl, int nbd) {
    int idx = -1;
    if (s.birth.year == 2006) idx = 0;
    else if (s.birth.year == 2007) idx = 1;
    else if (s.birth.year == 2008) idx = 2;
    
    if (idx != -1) {
        int pos = ind4.ne[idx];
        if (pos < MAX_INDEX) {
            ind4.tab[idx][pos].cle = s.student_id;
            ind4.tab[idx][pos].nb = nbl;
            ind4.tab[idx][pos].dep = nbd;
            ind4.ne[idx]++;
        }
    }
}

void add_to_study_year_index(Student s, int nbl, int nbd) {
    int idx = s.year_study - 1;
    if (idx >= 0 && idx < 5) {
        int pos = ind5.ne[idx];
        if (pos < MAX_INDEX) {
            ind5.tab[idx][pos].cle = s.student_id;
            ind5.tab[idx][pos].nb = nbl;
            ind5.tab[idx][pos].dep = nbd;
            ind5.ne[idx]++;
        }
    }
}

void save_index_to_file(char *filename) {
    FILE *f = fopen(filename, "wb");
    if (f == NULL) {
        printf("Error opening file %s for writing\n", filename);
        return;
    }
    
    // Save main index
    fwrite(&ind1.ne, sizeof(int), 1, f);
    fwrite(ind1.tab, sizeof(ind), ind1.ne, f);
    
    // Save other indexes
    fwrite(ind2.ne, sizeof(int), 8, f);
    fwrite(ind2.tab, sizeof(ind) * MAX_INDEX, 8, f);
    
    fwrite(ind3.ne, sizeof(int), 6, f);
    fwrite(ind3.tab, sizeof(ind) * MAX_INDEX, 6, f);
    
    fwrite(ind4.ne, sizeof(int), 3, f);
    fwrite(ind4.tab, sizeof(ind) * MAX_INDEX, 3, f);
    
    fwrite(ind5.ne, sizeof(int), 5, f);
    fwrite(ind5.tab, sizeof(ind) * MAX_INDEX, 5, f);
    
    fclose(f);
    C31 = 1; // One file write operation
    printf("Index saved to %s. Cost C31 = 1 file access\n", filename);
}

void load_index_from_file(char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        printf("Error opening file %s for reading\n", filename);
        return;
    }
    
    // Load main index
    fread(&ind1.ne, sizeof(int), 1, f);
    fread(ind1.tab, sizeof(ind), ind1.ne, f);
    
    // Load other indexes
    fread(ind2.ne, sizeof(int), 8, f);
    fread(ind2.tab, sizeof(ind) * MAX_INDEX, 8, f);
    
    fread(ind3.ne, sizeof(int), 6, f);
    fread(ind3.tab, sizeof(ind) * MAX_INDEX, 6, f);
    
    fread(ind4.ne, sizeof(int), 3, f);
    fread(ind4.tab, sizeof(ind) * MAX_INDEX, 3, f);
    
    fread(ind5.ne, sizeof(int), 5, f);
    fread(ind5.tab, sizeof(ind) * MAX_INDEX, 5, f);
    
    fclose(f);
    C32 = 1; // One file read operation
    printf("Index loaded from %s. Cost C32 = 1 file access\n", filename);
}

int binary_search_index(int key, int *bloc, int *dep) {
    C33 = 1; // Start counting comparisons
    
    int left = 0, right = ind1.ne - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        C33++; // Another comparison
        
        if (ind1.tab[mid].cle == key) {
            *bloc = ind1.tab[mid].nb;
            *dep = ind1.tab[mid].dep;
            return 1; // Found
        }
        
        if (ind1.tab[mid].cle < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return 0; // Not found
}

void display_main_index() {
    printf("\n=== MAIN INDEX (Student ID) ===\n");
    printf("Entries: %d\n", ind1.ne);
    for (int i = 0; i < ind1.ne; i++) {
        printf("  [%4d] ID: %6d | Block: %3d | Pos: %2d\n",
               i, ind1.tab[i].cle, ind1.tab[i].nb, ind1.tab[i].dep);
    }
    printf("===============================\n");
}

void display_blood_index() {
    const char *types[8] = {"O+", "A+", "B+", "O-", "A-", "AB+", "B-", "AB-"};
    
    printf("\n=== BLOOD TYPE INDEX (Residents Only) ===\n");
    for (int g = 0; g < 8; g++) {
        printf("  %s: %d students\n", types[g], ind2.ne[g]);
    }
    printf("=========================================\n");
}

void display_specialty_index() {
    const char *specs[6] = {"CPI", "SOC", "SIT", "SIQ", "SIL", "SID"};
    
    printf("\n=== SPECIALTY INDEX ===\n");
    for (int s = 0; s < 6; s++) {
        printf("  %s: %d students\n", specs[s], ind3.ne[s]);
    }
    printf("========================\n");
}

void display_birth_year_index() {
    int years[3] = {2006, 2007, 2008};
    
    printf("\n=== BIRTH YEAR INDEX ===\n");
    for (int y = 0; y < 3; y++) {
        printf("  %d: %d students\n", years[y], ind4.ne[y]);
    }
    printf("=========================\n");
}

void display_study_year_index() {
    printf("\n=== STUDY YEAR INDEX ===\n");
    for (int y = 0; y < 5; y++) {
        printf("  Year %d: %d students\n", y+1, ind5.ne[y]);
    }
    printf("========================\n");
}

void display_all_indexes() {
    display_main_index();
    display_blood_index();
    display_specialty_index();
    display_birth_year_index();
    display_study_year_index();
}

/* ==================== STUDENT OPERATIONS ==================== */

int randXY(int x, int y) {
    if (x > y) {
        int tmp = x;
        x = y;
        y = tmp;
    }
    return x + rand() % (y - x + 1);
}

int is_leap_year(int year) {
    if (year % 400 == 0) return 1;
    if (year % 100 == 0) return 0;
    if (year % 4 == 0) return 1;
    return 0;
}

int is_duplicate_id(int id) {
    for (int i = 0; i < ind1.ne; i++) {
        if (ind1.tab[i].cle == id) {
            return 1;
        }
    }
    return 0;
}

void randomStudent(Student *s) {
    // Generate unique ID
    do {
        s->student_id = randXY(1000, 9000);
    } while (is_duplicate_id(s->student_id));
    
    // Generate random name
    int n = randXY(4, 29);
    for (int i = 0; i < n; i++)
        s->family_name[i] = 'A' + randXY(0, 25);
    s->family_name[n] = '\0';
    
    n = randXY(4, 29);
    for (int i = 0; i < n; i++)
        s->first_name[i] = 'A' + randXY(0, 25);
    s->first_name[n] = '\0';
    
    // Generate birth date
    int year = randXY(2003, 2008);
    int month = randXY(1, 12);
    int maxd;
    
    if (month == 2) {
        maxd = is_leap_year(year) ? 29 : 28;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        maxd = 30;
    } else {
        maxd = 31;
    }
    
    s->birth.year = year;
    s->birth.month = month;
    s->birth.day = randXY(1, maxd);
    
    // Other fields
    s->wilaya_code = randXY(1, 58);
    s->gender = (randXY(0, 1) == 0) ? 'M' : 'F';
    
    switch(randXY(1, 8)) {
        case 1: strcpy(s->blood_type, "O+"); break;
        case 2: strcpy(s->blood_type, "A+"); break;
        case 3: strcpy(s->blood_type, "B+"); break;
        case 4: strcpy(s->blood_type, "O-"); break;
        case 5: strcpy(s->blood_type, "A-"); break;
        case 6: strcpy(s->blood_type, "AB+"); break;
        case 7: strcpy(s->blood_type, "B-"); break;
        case 8: strcpy(s->blood_type, "AB-"); break;
    }
    
    s->year_study = randXY(1, 5);
    
    if (s->year_study == 1 || s->year_study == 2) {
        strcpy(s->speciality, "CPI");
    } else if (s->year_study == 3) {
        strcpy(s->speciality, "SOC");
    } else {
        switch(randXY(1, 4)) {
            case 1: strcpy(s->speciality, "SIT"); break;
            case 2: strcpy(s->speciality, "SIQ"); break;
            case 3: strcpy(s->speciality, "SIL"); break;
            case 4: strcpy(s->speciality, "SID"); break;
        }
    }
    
    s->resident_uc = randXY(0, 1);
}

void ins_tnof(Student std) {
    C34 = 0; // Reset cost counter
    
    int last = get_last_block_index(&fich1);
    TBloc buf1, buf2;
    int nbl, nbd;
    
    if (last == -1) {
        // First block
        alloc_bloc(&buf2);
        buf2.t[0] = std;
        buf2.Nb = 1;
        w_block(&fich1, 0, &buf2);
        
        seth(&fich1, 1, 0);
        seth(&fich1, 2, 1);
        seth(&fich1, 3, 0);
        nbl = 0;
        nbd = 1;
        C34 = 1; // One block write
    } else {
        r_block(&fich1, last, &buf1);
        C34++; // One block read
        
        if (buf1.Nb == MAX) {
            // Create new block
            w_block(&fich1, last, &buf1);
            C34++; // One block write
            
            alloc_bloc(&buf2);
            buf2.t[0] = std;
            buf2.Nb = 1;
            buf2.suiv = -1;
            
            buf1.suiv = last + 1;
            w_block(&fich1, last, &buf1);
            w_block(&fich1, last + 1, &buf2);
            
            seth(&fich1, 3, last + 1);
            nbl = last + 1;
            nbd = 1;
            C34 += 2; // Two more block writes
        } else {
            // Add to existing block
            buf1.t[buf1.Nb] = std;
            buf1.Nb++;
            nbl = last;
            nbd = buf1.Nb;
            w_block(&fich1, last, &buf1);
            C34++; // One block write
        }
        
        int nb_enreg = get_total_records(&fich1);
        seth(&fich1, 2, nb_enreg + 1);
    }
    
    // Add to all indexes
    add_to_main_index(std, nbl, nbd);
    add_to_blood_index(std, nbl, nbd);
    add_to_specialty_index(std, nbl, nbd);
    add_to_birth_year_index(std, nbl, nbd);
    add_to_study_year_index(std, nbl, nbd);
    
    printf("Student inserted. Cost C34 = %d block accesses\n", C34);
}

void search_student_by_id() {
    int id, bloc, dep;
    printf("Enter student ID to search: ");
    scanf("%d", &id);
    
    int found = binary_search_index(id, &bloc, &dep);
    
    if (found) {
        TBloc buf;
        r_block(&fich1, bloc, &buf);
        
        if (dep >= 1 && dep <= buf.Nb) {
            Student s = buf.t[dep - 1];
            display_student_info(s);
        }
        printf("Search cost C33 = %d comparisons\n", C33);
    } else {
        printf("Student with ID %d not found.\n", id);
    }
}

void insert_new_student() {
    Student new_student;
    randomStudent(&new_student);
    
    printf("\nNew student generated:\n");
    display_student_info(new_student);
    
    char confirm;
    printf("\nInsert this student? (y/n): ");
    scanf(" %c", &confirm);
    
    if (confirm == 'y' || confirm == 'Y') {
        ins_tnof(new_student);
    }
}

void delete_student() {
    int id;
    printf("Enter student ID to delete: ");
    scanf("%d", &id);
    
    int bloc, dep;
    int found = binary_search_index(id, &bloc, &dep);
    
    if (!found) {
        printf("Student not found.\n");
        return;
    }
    
    // Read the block containing the student
    TBloc buf;
    r_block(&fich1, bloc, &buf);
    C35 = 1; // One read
    
    if (dep < 1 || dep > buf.Nb) {
        printf("Invalid position.\n");
        return;
    }
    
    Student to_delete = buf.t[dep - 1];
    
    // Get last block
    int last = get_last_block_index(&fich1);
    TBloc last_buf;
    r_block(&fich1, last, &last_buf);
    C35++; // Another read
    
    if (bloc == last) {
        // Delete from last block
        if (dep == buf.Nb) {
            // Last element in block
            buf.Nb--;
        } else {
            // Move last element to deleted position
            buf.t[dep - 1] = last_buf.t[last_buf.Nb - 1];
            buf.Nb--;
        }
    } else {
        // Move last element from last block to deleted position
        buf.t[dep - 1] = last_buf.t[last_buf.Nb - 1];
        last_buf.Nb--;
        w_block(&fich1, last, &last_buf);
        C35++; // One write
    }
    
    w_block(&fich1, bloc, &buf);
    C35++; // One write
    
    // Update record count
    int total = get_total_records(&fich1);
    seth(&fich1, 2, total - 1);
    
    printf("Student deleted. Cost C35 = %d block accesses\n", C35);
}

void modify_student_firstname() {
    int id;
    printf("Enter student ID to modify: ");
    scanf("%d", &id);
    
    int bloc, dep;
    int found = binary_search_index(id, &bloc, &dep);
    
    if (!found) {
        printf("Student not found.\n");
        return;
    }
    
    TBloc buf;
    r_block(&fich1, bloc, &buf);
    C36 = 1; // One read
    
    if (dep < 1 || dep > buf.Nb) {
        printf("Invalid position.\n");
        return;
    }
    
    printf("Current first name: %s\n", buf.t[dep - 1].first_name);
    printf("Enter new first name: ");
    char new_name[30];
    scanf("%29s", new_name);
    
    strcpy(buf.t[dep - 1].first_name, new_name);
    w_block(&fich1, bloc, &buf);
    C36++; // One write
    
    printf("Student modified. Cost C36 = %d block accesses\n", C36);
}

void display_student_info(Student s) {
    printf("\n=== STUDENT INFO ===\n");
    printf("ID: %d\n", s.student_id);
    printf("Name: %s %s\n", s.family_name, s.first_name);
    printf("Birth Date: %02d/%02d/%04d\n", s.birth.day, s.birth.month, s.birth.year);
    printf("Wilaya: %d\n", s.wilaya_code);
    printf("Gender: %c\n", s.gender);
    printf("Blood Type: %s\n", s.blood_type);
    printf("Specialty: %s\n", s.speciality);
    printf("Study Year: %d\n", s.year_study);
    printf("Resident UC: %s\n", s.resident_uc ? "Yes" : "No");
    printf("====================\n");
}

void display_students_by_blood_and_resident() {
    char blood_type[4];
    printf("Enter blood type (e.g., O+, A-, AB+): ");
    scanf("%3s", blood_type);
    
    int idx = get_blood_type_index(blood_type);
    if (idx == -1) {
        printf("Invalid blood type.\n");
        return;
    }
    
    C41 = 0;
    printf("\n=== Students with blood type %s (Residents Only) ===\n", blood_type);
    
    int count = 0;
    for (int i = 0; i < ind2.ne[idx]; i++) {
        int bloc = ind2.tab[idx][i].nb;
        int dep = ind2.tab[idx][i].dep;
        
        TBloc buf;
        r_block(&fich1, bloc, &buf);
        C41++; // One read per student
        
        if (dep >= 1 && dep <= buf.Nb) {
            Student s = buf.t[dep - 1];
            if (s.resident_uc == 1) {
                printf("%d. ID: %d | %s %s\n", ++count, s.student_id, s.family_name, s.first_name);
            }
        }
    }
    
    printf("Found %d students. Cost C41 = %d block accesses\n", count, C41);
}

void display_students_by_specialty() {
    char specialty[4];
    printf("Enter specialty (CPI, SOC, SIT, SIQ, SIL, SID): ");
    scanf("%3s", specialty);
    
    int idx = get_specialty_index(specialty);
    if (idx == -1) {
        printf("Invalid specialty.\n");
        return;
    }
    
    C42 = 0;
    printf("\n=== Students in specialty %s ===\n", specialty);
    
    for (int i = 0; i < ind3.ne[idx]; i++) {
        int bloc = ind3.tab[idx][i].nb;
        int dep = ind3.tab[idx][i].dep;
        
        TBloc buf;
        r_block(&fich1, bloc, &buf);
        C42++; // One read per student
        
        if (dep >= 1 && dep <= buf.Nb) {
            Student s = buf.t[dep - 1];
            printf("%d. ID: %d | %s %s | Year: %d\n", 
                   i+1, s.student_id, s.family_name, s.first_name, s.year_study);
        }
    }
    
    printf("Total: %d students. Cost C42 = %d block accesses\n", ind3.ne[idx], C42);
}

int calculate_age(Student s) {
    // Simple age calculation (for demonstration)
    return 2025 - s.birth.year;
}

void display_students_under_20_years() {
    int y1, y2;
    printf("Enter birth year range [Y1 Y2] (e.g., 2003 2005): ");
    scanf("%d %d", &y1, &y2);
    
    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }
    
    C43 = 0;
    printf("\n=== Students under 20 years old (born %d-%d) ===\n", y1, y2);
    
    int count = 0;
    // We need to scan all students (simplified approach)
    int last_block = get_last_block_index(&fich1);
    
    for (int blk = 0; blk <= last_block; blk++) {
        TBloc buf;
        r_block(&fich1, blk, &buf);
        C43++; // One read per block
        
        for (int i = 0; i < buf.Nb; i++) {
            Student s = buf.t[i];
            int age = calculate_age(s);
            if (age < 20 && s.birth.year >= y1 && s.birth.year <= y2) {
                printf("%d. ID: %d | %s %s | Born: %d | Age: %d\n",
                       ++count, s.student_id, s.family_name, s.first_name,
                       s.birth.year, age);
            }
        }
    }
    
    printf("Found %d students. Cost C43 = %d block accesses\n", count, C43);
}

void display_students_by_study_year() {
    int year;
    printf("Enter study year (1-5): ");
    scanf("%d", &year);
    
    if (year < 1 || year > 5) {
        printf("Invalid year.\n");
        return;
    }
    
    int idx = year - 1;
    C44 = 0;
    printf("\n=== Students in study year %d ===\n", year);
    
    for (int i = 0; i < ind5.ne[idx]; i++) {
        int bloc = ind5.tab[idx][i].nb;
        int dep = ind5.tab[idx][i].dep;
        
        TBloc buf;
        r_block(&fich1, bloc, &buf);
        C44++; // One read per student
        
        if (dep >= 1 && dep <= buf.Nb) {
            Student s = buf.t[dep - 1];
            printf("%d. ID: %d | %s %s | Specialty: %s\n",
                   i+1, s.student_id, s.family_name, s.first_name, s.speciality);
        }
    }
    
    printf("Total: %d students. Cost C44 = %d block accesses\n", ind5.ne[idx], C44);
}

void create_cp_file() {
    printf("\n=== CREATING STUDENTS_CP.BIN WITH 75%% LOAD FACTOR ===\n");
    
    // First, count CP students (years 1 and 2)
    int cp_student_count = 0;
    for (int year_idx = 0; year_idx < 2; year_idx++) {
        cp_student_count += ind5.ne[year_idx];
    }
    
    if (cp_student_count == 0) {
        printf("No CP students found (years 1CP and 2CP).\n");
        printf("Please create students first using Option 2.\n");
        return;
    }
    
    printf("Found %d CP students (1CP + 2CP).\n", cp_student_count);
    
    // Calculate for 75% load factor
    // MAX = 40 students per block at 100%
    // 75% of MAX = 30 students per block
    int students_per_block_75 = (int)(MAX * 0.75); // 30 students
    
    // Calculate required blocks: ceil(cp_student_count / 30)
    int required_blocks = (cp_student_count + students_per_block_75 - 1) / students_per_block_75;
    int total_capacity = required_blocks * MAX;
    int target_capacity = required_blocks * students_per_block_75;
    
    printf("\n=== 75%% LOAD FACTOR CALCULATION ===\n");
    printf("Students per block at 100%%: %d\n", MAX);
    printf("Students per block at 75%%:  %d\n", students_per_block_75);
    printf("Required blocks:             %d\n", required_blocks);
    printf("Total capacity at 100%%:      %d students\n", total_capacity);
    printf("Target capacity at 75%%:      %d students\n", target_capacity);
    printf("Actual CP students:          %d students\n", cp_student_count);
    
    // Create the CP file
    LNOF cp_file;
    openLNOF(&cp_file, "Students_CP.bin", 'n');
    
    C5 = 0;
    int inserted_count = 0;
    int current_block_index = 0;
    TBloc current_block;
    alloc_bloc(&current_block);
    
    printf("\n=== INSERTING CP STUDENTS ===\n");
    
    // Collect and insert CP students
    for (int year_idx = 0; year_idx < 2; year_idx++) {
        for (int i = 0; i < ind5.ne[year_idx]; i++) {
            int bloc = ind5.tab[year_idx][i].nb;
            int dep = ind5.tab[year_idx][i].dep;
            
            TBloc source_block;
            r_block(&fich1, bloc, &source_block);
            C5++; // One read
            
            if (dep >= 1 && dep <= source_block.Nb) {
                Student s = source_block.t[dep - 1];
                
                // Add student to current block
                current_block.t[current_block.Nb] = s;
                current_block.Nb++;
                inserted_count++;
                
                // Check if block is at 75% capacity
                if (current_block.Nb >= students_per_block_75) {
                    // Write the block to file
                    w_block(&cp_file, current_block_index, &current_block);
                    C5++; // One write
                    
                    // Move to next block if more students remain
                    if (inserted_count < cp_student_count) {
                        current_block_index++;
                        alloc_bloc(&current_block);
                    }
                }
            }
        }
    }
    
    // Write the last block if it has students
    if (current_block.Nb > 0) {
        w_block(&cp_file, current_block_index, &current_block);
        C5++; // One write
    }
    
    // Update file header
    seth(&cp_file, 1, 0);  // Header block
    seth(&cp_file, 2, inserted_count);  // Total records
    seth(&cp_file, 3, current_block_index);  // Last block index
    
    closeLNOF(&cp_file);
    
    // Calculate actual load factor
    float actual_load_factor = (inserted_count * 100.0) / total_capacity;
    
    printf("\n✓ Students_CP.bin created successfully!\n");
    printf("\n=== FINAL STATISTICS ===\n");
    printf("CP students inserted:      %d\n", inserted_count);
    printf("Blocks used:               %d\n", current_block_index + 1);
    printf("Maximum capacity:          %d students\n", total_capacity);
    printf("Actual load factor:        %.2f%%\n", actual_load_factor);
    
    // Verify load factor
    if (fabs(actual_load_factor - 75.0) < 2.0) {
        printf("✓ SUCCESS: Load factor is approximately 75%%\n");
    } else if (actual_load_factor < 75.0) {
        printf("⚠ WARNING: Load factor is %.2f%% (less than 75%%)\n", actual_load_factor);
        printf("  This happens when the last block is not completely filled.\n");
    } else {
        printf("⚠ WARNING: Load factor is %.2f%% (more than 75%%)\n", actual_load_factor);
        printf("  This happens when rounding up blocks.\n");
    }
    
    printf("\nCost C5 = %d block accesses\n", C5);
}

/* ==================== UTILITY FUNCTIONS ==================== */

void printStudent(const Student *s) {
    printf("ID: %d | %s %s | Birth: %02d/%02d/%04d | W:%d | %c | %s | %s | Y:%d | Res:%d\n",
           s->student_id,
           s->family_name,
           s->first_name,
           s->birth.day, s->birth.month, s->birth.year,
           s->wilaya_code,
           s->gender,
           s->blood_type,
           s->speciality,
           s->year_study,
           s->resident_uc);
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int get_valid_int(const char *prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            if (value >= min && value <= max) {
                clear_input_buffer();
                return value;
            }
        }
        printf("Invalid input. Please enter a number between %d and %d.\n", min, max);
        clear_input_buffer();
    }
}

void wait_for_enter() {
    printf("\nPress Enter to continue...");
    clear_input_buffer();
    getchar();
}

/* ==================== MENU & MAIN FUNCTIONS ==================== */

void display_menu() {
    printf("\n============ SFSD TP2 - STUDENT DATABASE ============\n");
    printf("1.  Create/Open STUDENTS_ESI.BIN file\n");
    printf("2.  Create N random students (Initial load)\n");
    printf("3.  Display ALL files after creation (COMPLETE LIST)\n");
    printf("4.  Display ALL files in detailed format\n");
    printf("5.  Save index to TOF file\n");
    printf("6.  Load index from TOF file\n");
    printf("7.  Search student by ID\n");
    printf("8.  Insert new student\n");
    printf("9.  Delete student\n");
    printf("10. Modify student first name\n");
    printf("11. Display students by blood type + resident UC\n");
    printf("12. Display students by specialty\n");
    printf("13. Display students under 20 years [Y1,Y2]\n");
    printf("14. Display students by study year\n");
    printf("15. Create Students_CP.bin (75%% load)\n");
    printf("16. Display file header\n");
    printf("17. Display block content\n");
    printf("18. Display entire file (simple format)\n");
    printf("19. Display all indexes\n");
    printf("20. Display cost summary\n");
    printf("0.  Exit\n");
    printf("=====================================================\n");
    printf("Choice: ");
}

void create_initial_students() {
    int N;
    printf("Enter number of students to create: ");
    scanf("%d", &N);
    
    if (N <= 0 || N > 10000) {
        printf("Invalid number. Please enter between 1 and 10000.\n");
        return;
    }
    
    printf("\nCreating %d random students...\n", N);
    printf("════════════════════════════════════════════════════════════════\n");
    
    // Reset cost counters for this operation
    C2l = 0;
    C2e = 0;
    
    for (int i = 0; i < N; i++) {
        Student s;
        randomStudent(&s);
        ins_tnof(s);
        
        // Show progress every 10% or 100 students
        if ((i + 1) % 100 == 0 || (i + 1) == N || (i + 1) % (N/10) == 0) {
            printf("  Created %d/%d students (%.1f%%)\n", i + 1, N, (i + 1) * 100.0 / N);
        }
    }
    
    printf("════════════════════════════════════════════════════════════════\n");
    printf("✓ SUCCESSFULLY CREATED %d STUDENTS\n\n", N);
    
    // Show final statistics
    int total_records = get_total_records(&fich1);
    int last_block = get_last_block_index(&fich1);
    
    printf("=== FINAL STATISTICS ===\n");
    printf("Total students in file: %d\n", total_records);
    printf("Total blocks used: %d\n", last_block + 1);
    printf("Block capacity: %d students per block\n", MAX);
    printf("Current fill percentage: %.1f%%\n", 
           (total_records * 100.0) / ((last_block + 1) * MAX));
    
    printf("\n=== COST ANALYSIS ===\n");
    printf("Block reads (C2l): %d\n", C2l);
    printf("Block writes (C2e): %d\n", C2e);
    printf("Total I/O operations: %d\n", C2l + C2e);
    printf("Average operations per student: %.2f\n", (C2l + C2e) / (float)N);
    
    // Show index statistics
    printf("\n=== INDEX STATISTICS ===\n");
    printf("Main index entries: %d\n", ind1.ne);
    
    // Ask if user wants to display the complete file
    char display_choice;
    printf("\nDo you want to display ALL students now? (y/n): ");
    scanf(" %c", &display_choice);
    clear_input_buffer();
    
    if (display_choice == 'y' || display_choice == 'Y') {
        printf("\n");
        display_file_after_creation();
    } else {
        printf("\nYou can view ALL students later using Option 3 in the menu.\n");
    }
}

void display_file_after_creation() {
    if (!fich1.f || !fich1.en_tete) {
        printf("File not opened. Please open/create file first.\n");
        return;
    }
    
    printf("\n=== DISPLAYING ALL STUDENTS AFTER CREATION ===\n");
    
    // Display header info first
    display_header(&fich1);
    
    // Get file statistics
    int total_records = get_total_records(&fich1);
    int last_block = get_last_block_index(&fich1);
    
    if (total_records == 0) {
        printf("File is empty. No students created yet.\n");
        return;
    }
    
    printf("\n=== FILE STATISTICS ===\n");
    printf("Total students: %d\n", total_records);
    printf("Total blocks: %d\n", last_block + 1);
    printf("Average students per block: %.2f\n", (float)total_records / (last_block + 1));
    printf("File size: %.2f KB\n", (sizeof(Theader) + (last_block + 1) * sizeof(TBloc)) / 1024.0);
    printf("========================\n");
    
    // Display ALL students from ALL blocks
    printf("\n=== COMPLETE STUDENT LIST (ALL %d STUDENTS) ===\n", total_records);
    
    int student_count = 0;
    for (int blk = 0; blk <= last_block; blk++) {
        TBloc current_block;
        r_block(&fich1, blk, &current_block);
        
        printf("\n════════════════════════════════════════════════════════════════════════\n");
        printf("BLOCK %d - %d STUDENTS\n", blk, current_block.Nb);
        printf("════════════════════════════════════════════════════════════════════════\n");
        
        for (int i = 0; i < current_block.Nb; i++) {
            Student s = current_block.t[i];
            printf("\nSTUDENT #%d (Block %d, Position %d)\n", ++student_count, blk, i+1);
            printf("  ID:            %d\n", s.student_id);
            printf("  Name:          %s %s\n", s.family_name, s.first_name);
            printf("  Birth Date:    %02d/%02d/%04d\n", s.birth.day, s.birth.month, s.birth.year);
            printf("  Wilaya:        %d\n", s.wilaya_code);
            printf("  Gender:        %c\n", s.gender);
            printf("  Blood Type:    %s\n", s.blood_type);
            printf("  Study Year:    %d\n", s.year_study);
            printf("  Specialty:     %s\n", s.speciality);
            printf("  Resident UC:   %s\n", s.resident_uc ? "Yes" : "No");
            printf("  ──────────────────────────────────────────────────────────\n");
        }
    }
    
    printf("\n════════════════════════════════════════════════════════════════════════\n");
    printf("END OF FILE - Total: %d students in %d blocks\n", student_count, last_block + 1);
    printf("════════════════════════════════════════════════════════════════════════\n");
    
    // Display index summary
    printf("\n=== INDEX SUMMARY ===\n");
    printf("Main index entries: %d\n", ind1.ne);
    
    // Display detailed index information
    printf("\n--- Detailed Index Counts ---\n");
    
    // Blood type index
    const char *blood_types[8] = {"O+", "A+", "B+", "O-", "A-", "AB+", "B-", "AB-"};
    printf("Blood Type Index (Residents Only):\n");
    int total_blood_residents = 0;
    for (int b = 0; b < 8; b++) {
        printf("  %s: %d students\n", blood_types[b], ind2.ne[b]);
        total_blood_residents += ind2.ne[b];
    }
    printf("  Total residents with blood index: %d\n", total_blood_residents);
    
    // Specialty index
    const char *specs[6] = {"CPI", "SOC", "SIT", "SIQ", "SIL", "SID"};
    printf("\nSpecialty Index:\n");
    for (int s = 0; s < 6; s++) {
        printf("  %s: %d students\n", specs[s], ind3.ne[s]);
    }
    
    // Birth year index
    printf("\nBirth Year Index:\n");
    printf("  2006: %d students\n", ind4.ne[0]);
    printf("  2007: %d students\n", ind4.ne[1]);
    printf("  2008: %d students\n", ind4.ne[2]);
    
    // Study year index
    printf("\nStudy Year Index:\n");
    int total_students_by_year = 0;
    for (int y = 0; y < 5; y++) {
        printf("  Year %d: %d students\n", y + 1, ind5.ne[y]);
        total_students_by_year += ind5.ne[y];
    }
    printf("  Total in index: %d (Should match file total: %d)\n", total_students_by_year, total_records);
    
    // CP vs CS breakdown
    int cp_count = ind5.ne[0] + ind5.ne[1]; // 1CP + 2CP
    int cs_count = ind5.ne[2] + ind5.ne[3] + ind5.ne[4]; // 1CS + 2CS + 3CS
    printf("\nProgram Breakdown:\n");
    printf("  CP students: %d (%.1f%%)\n", cp_count, (cp_count * 100.0) / total_records);
    printf("  CS students: %d (%.1f%%)\n", cs_count, (cs_count * 100.0) / total_records);
    
    printf("=====================\n");
}

void display_all_files_detailed() {
    if (!fich1.f || !fich1.en_tete) {
        printf("File not opened. Please open/create file first.\n");
        return;
    }
    
    int total_records = get_total_records(&fich1);
    int last_block = get_last_block_index(&fich1);
    
    if (total_records == 0) {
        printf("File is empty.\n");
        return;
    }
    
    printf("\n╔════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                              COMPLETE FILE - ALL %d STUDENTS IN DETAIL                           ║\n", total_records);
    printf("╚════════════════════════════════════════════════════════════════════════════════════════════════════╝\n");
    
    int global_student_num = 1;
    
    for (int blk = 0; blk <= last_block; blk++) {
        TBloc block;
        r_block(&fich1, blk, &block);
        
        printf("\n┌────────────────────────────────────────────────────────────────────────────────────────────────────┐\n");
        printf("│ BLOCK %-3d │ Students: %-3d/%-3d │ Next: %-3d │ Fill: %5.1f%%                                │\n",
               blk, block.Nb, MAX, block.suiv, (block.Nb * 100.0) / MAX);
        printf("└────────────────────────────────────────────────────────────────────────────────────────────────────┘\n");
        
        for (int pos = 0; pos < block.Nb; pos++) {
            Student s = block.t[pos];
            
            printf("  ┌─[Student #%04d]─────────────────────────────────────────────────────────────────────────────┐\n", global_student_num);
            printf("  │ ID: %-6d │ Name: %-15s %-15s │ Birth: %02d/%02d/%04d │ W:%02d │ %c │\n",
                   s.student_id,
                   s.family_name,
                   s.first_name,
                   s.birth.day, s.birth.month, s.birth.year,
                   s.wilaya_code,
                   s.gender);
            printf("  │ Blood: %-3s │ Year: %d │ Spec: %-3s │ Resident: %-3s │ Block: %d │ Pos: %d │\n",
                   s.blood_type,
                   s.year_study,
                   s.speciality,
                   s.resident_uc ? "Yes" : "No",
                   blk, pos+1);
            printf("  └─────────────────────────────────────────────────────────────────────────────────────────────┘\n");
            
            global_student_num++;
        }
        
        // Show block separator if not last block
        if (blk < last_block) {
            printf("\n  ┌─────────────────────────────────────────────────────────────────────────────────────────────┐\n");
            printf("  │                                     Next Block: %-3d                                       │\n", block.suiv);
            printf("  └─────────────────────────────────────────────────────────────────────────────────────────────┘\n\n");
        }
    }
    
    printf("\n════════════════════════════════════════════════════════════════════════════════════════════════════\n");
    printf("SUMMARY: %d students in %d blocks │ File: STUDENTS_ESI.BIN │ Size: %.2f KB\n",
           total_records, last_block + 1,
           (sizeof(Theader) + (last_block + 1) * sizeof(TBloc)) / 1024.0);
    printf("════════════════════════════════════════════════════════════════════════════════════════════════════\n");
}

void display_cost_summary() {
    printf("\n=== COST SUMMARY ===\n");
    printf("C2 (Creation): %d reads + %d writes\n", C2l, C2e);
    printf("C31 (Save index): %d\n", C31);
    printf("C32 (Load index): %d\n", C32);
    printf("C33 (Search): %d\n", C33);
    printf("C34 (Insert): %d\n", C34);
    printf("C35 (Delete): %d\n", C35);
    printf("C36 (Modify): %d\n", C36);
    printf("C41 (Blood+Resident): %d\n", C41);
    printf("C42 (Specialty): %d\n", C42);
    printf("C43 (Under 20): %d\n", C43);
    printf("C44 (Study year): %d\n", C44);
    printf("C5 (CP file): %d\n", C5);
    printf("===================\n");
}

/* ==================== MAIN FUNCTION ==================== */

int main() {
    srand((unsigned int)time(NULL));
    init_indexes();
    
    int choice;
    int file_created = 0;
    
    printf("SFSD TP2 - File with Dense Index and TOF File\n");
    printf("=============================================\n");
    
    do {
        display_menu();
        scanf("%d", &choice);
        clear_input_buffer();
        
        switch(choice) {
            case 1: {
                char mode;
                printf("Open mode - (N)ew or (A)ppend? ");
                scanf("%c", &mode);
                clear_input_buffer();
                
                openLNOF(&fich1, "STUDENTS_ESI.BIN", mode);
                file_created = 1;
                printf("File opened successfully.\n");
                break;
            }
            
            case 2:
                if (!file_created) {
                    printf("Please open/create file first (option 1).\n");
                } else {
                    create_initial_students();
                }
                break;
                
            case 3:
                if (!file_created) {
                    printf("Please open/create file first (option 1).\n");
                } else {
                    display_file_after_creation();
                }
                break;
                
            case 4:
                if (!file_created) {
                    printf("Please open/create file first (option 1).\n");
                } else {
                    display_all_files_detailed();
                }
                break;
                
            case 5:
                save_index_to_file("StudentID_INDEX.idx");
                break;
                
            case 6:
                load_index_from_file("StudentID_INDEX.idx");
                break;
                
            case 7:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    search_student_by_id();
                }
                break;
                
            case 8:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    insert_new_student();
                }
                break;
                
            case 9:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    delete_student();
                }
                break;
                
            case 10:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    modify_student_firstname();
                }
                break;
                
            case 11:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    display_students_by_blood_and_resident();
                }
                break;
                
            case 12:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    display_students_by_specialty();
                }
                break;
                
            case 13:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    display_students_under_20_years();
                }
                break;
                
            case 14:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    display_students_by_study_year();
                }
                break;
                
            case 15:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    create_cp_file();
                }
                break;
                
            case 16:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    display_header(&fich1);
                }
                break;
                
            case 17:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    int block_num;
                    printf("Enter block number: ");
                    scanf("%d", &block_num);
                    display_block_content(block_num);
                }
                break;
                
            case 18:
                if (!file_created) {
                    printf("Please open file first.\n");
                } else {
                    display_entire_file(&fich1);
                }
                break;
                
            case 19:
                display_all_indexes();
                break;
                
            case 20:
                display_cost_summary();
                break;
                
            case 0:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
        if (choice != 0) {
            wait_for_enter();
        }
        
    } while (choice != 0);
    
    if (file_created) {
        closeLNOF(&fich1);
    }
    
    return 0;
}
