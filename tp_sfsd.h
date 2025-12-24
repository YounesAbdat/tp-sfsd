#ifndef TP_SFSD_H
#define TP_SFSD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ==================== CONSTANTS ==================== */
#define MAX 40
#define MAX_INDEX 8000

/* ==================== STRUCTURES ==================== */

/* ---- Date ---- */
typedef struct {
    int day;
    int month;
    int year;
} Date;

/* ---- Enregistrement étudiant ---- */
typedef struct {
    int  student_id;
    char family_name[30];
    char first_name[30];
    Date birth;
    int  wilaya_code;
    char gender;
    char blood_type[4];
    char speciality[4];
    int  year_study;
    int  resident_uc;
} Student;

/* ---- Index entry ---- */
typedef struct {
    int cle;
    int nb;
    int dep;
} ind;

/* ---- Index structures ---- */
typedef struct {
    ind tab[MAX_INDEX];
    int ne;
} indexp;

typedef struct {
    ind tab[8][MAX_INDEX];
    int ne[8];
} index2;

typedef struct {
    ind tab[6][MAX_INDEX];
    int ne[6];
} index3;

typedef struct {
    ind tab[3][MAX_INDEX];
    int ne[3];
} index4;

typedef struct {
    ind tab[5][MAX_INDEX];
    int ne[5];
} index5;

/* ---- Block structure ---- */
typedef struct {
    Student t[MAX];
    int Nb;
    int suiv;
} TBloc;

/* ---- File header ---- */
typedef struct {
    int num_Btete;
    int nb_enreg;
    int nb_bloc;
} Theader;

/* ---- LNOF file structure ---- */
typedef struct {
    FILE    *f;      // fichier binaire
    Theader *en_tete;// en-tête en mémoire centrale
} LNOF;

/* ==================== GLOBAL VARIABLES ==================== */
extern LNOF fich1;
extern indexp ind1;
extern index2 ind2;
extern index3 ind3;
extern index4 ind4;
extern index5 ind5;

/* Cost counters */
extern int C2e, C2l;
extern int C31, C32, C33, C34, C35, C36, C41, C42, C43, C44, C5;

/* ==================== FUNCTION PROTOTYPES ==================== */

/* ---------- LNOF File Operations ---------- */
void openLNOF (LNOF *fichier, char nom_fich[30], char mode);
void closeLNOF(LNOF *fichier);
void w_block  (LNOF *fichier, int i, TBloc *buf);
void r_block  (LNOF *fichier, int i, TBloc *buf);
void seth     (LNOF *fichier, int num_caract, int val);
int  geth     (LNOF *fichier, int num_caract);
void alloc_bloc(TBloc *buf);
void display_header(LNOF *fichier);
void display_block_content(int block_num);
void display_entire_file(LNOF *fichier);
int get_last_block_index(LNOF *fichier);
int get_total_records(LNOF *fichier);

/* ---------- Index Operations ---------- */
void init_indexes();
int get_blood_type_index(char *blood_type);
int get_specialty_index(char *speciality);
void add_to_main_index(Student s, int nbl, int nbd);
void add_to_blood_index(Student s, int nbl, int nbd);
void add_to_specialty_index(Student s, int nbl, int nbd);
void add_to_birth_year_index(Student s, int nbl, int nbd);
void add_to_study_year_index(Student s, int nbl, int nbd);
void save_index_to_file(char *filename);
void load_index_from_file(char *filename);
int binary_search_index(int key, int *bloc, int *dep);
void display_all_indexes();
void display_main_index();
void display_blood_index();
void display_specialty_index();
void display_birth_year_index();
void display_study_year_index();

/* ---------- Student Operations ---------- */
int randXY(int x, int y);
int is_leap_year(int year);
int is_duplicate_id(int id);
void randomStudent(Student *s);
void ins_tnof(Student std);
void search_student_by_id();
void insert_new_student();
void delete_student();
void modify_student_firstname();
void display_student_info(Student s);
void display_students_by_blood_and_resident();
void display_students_by_specialty();
int calculate_age(Student s);
void display_students_under_20_years();
void display_students_by_study_year();
void create_cp_file();

/* ---------- Utility Functions ---------- */
void printStudent(const Student *s);
void clear_input_buffer();
int get_valid_int(const char *prompt, int min, int max);
void wait_for_enter();

/* ---------- Menu & Main Functions ---------- */
void display_menu();
void create_initial_students();
void display_cost_summary();
void display_file_after_creation();

#endif /* TP2_SFSD_H */