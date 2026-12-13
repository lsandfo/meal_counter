#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>


// Makros wenn das kein Test ist
#ifdef TESTS
#define VERSION "Testversion"

#else

#define VERSION "0.4.6-C"


#endif



#define PRICE 2.50
#define BF_SIZE 12

char SAVE[30];

char buffer[BF_SIZE];
FILE* save_file;

unsigned int days = 0;
float value = 0.00 ;
char date[11] = "1970.01.01";


// get_date speichert das aktuelle Datum nach YYYY.mm.dd in `date`
void get_date(){
  time_t tbuff = time(NULL);
  struct tm *now = localtime(&tbuff);
  strftime(date, 11, "%Y.%m.%d", now);
  
}


// load_save() läd die Werte aus dem savefile oder erstellt ein neues
void load_save(){
  if((save_file = fopen(SAVE, "r")) == NULL){
    printf("Noch kein Savefile gefunden. lege neues unter '%s' an\n", SAVE);
    save_file = fopen(SAVE, "w");
  }
  else{
    fscanf(save_file,"%u;%f;%s", &days, &value, date);
  } 
  fclose(save_file);
}

// get_and_save() berechnet den aktuellen Preis und speichert die Tage + Preis im savefile
void get_and_save(){
    save_file = fopen(SAVE, "w");
    value = days * PRICE;
    fprintf(save_file, "%u;%0.2f;%s", days, value, date);
    printf("Tage:\t%12u\nKosten:\t%12.2f\nStand:\t%12s\n", days, value, date);
    fclose(save_file);
}


// Tag addieren, außer days ist 0 oder date ist gleich wie heute
void add_day(){
  char tmp[11];
  strcpy(tmp, date);
  get_date();
  if((strcmp(tmp,date) == 0) && (days > 0 )){
    printf("Heute wurde bereits erhöht!\n");
  } else {
    ++days;
  }
  get_and_save();
}

// Tag subtraieren
void rm_day(){
  --days;
  get_and_save();
}

// Tage Resetten
void rst_days(){
  days = 0;
  get_and_save();
}

void get_help(){
  printf("Optionen:\n"
	 "-h\t\tDiese Hilfe\n"
	 "-a\t\tTag addieren"
	 "-m\t\tTag abziehen\n"
	 "-r\t\tDaten Resetten\n"
	 "-s NUM\tTag auf NUM setzen\n"
	 "-i\t\tDaten anzeigen\n"
   "-v\t\tVersion anzeigen\n"
	 "Kein Arg\tEinen Tag addieren\n\n");
  get_and_save();
}


#ifndef TESTS
// Main
int main(int argc, char** argv){
  char* save = getenv("HOME");
  if ( save == NULL){
    printf("HOME nicht gesetzt, bitte setzen!\n");
    return 1;   
  } else {
    sprintf(SAVE, "%s/.meal_counter", save);
  }
  
  int opt;
  load_save();
  if(argc <= 1){
    add_day();
  }
  while((opt = getopt(argc, argv, "harmis:v")) != -1){
    switch(opt){
    case 'h':
      get_help();
      break;
    case 'a':
      add_day();
      break;
      
    case 'r':
      rst_days();
      break;
      
    case 'm':
      rm_day();
      break;
    case 'i':
      get_and_save();
      break;

    case 's':
      days = atoi(optarg);
      get_and_save();
      break;
    case 'v':
      printf("Version:%s\n", VERSION);
    }

  }
  
  return 0;
}
#endif


#ifdef TESTS
#include <assert.h>



int main(){
  strcpy(SAVE, "./testsave");
  printf("Test: Save-Erstellen, Tag sollte 1 sein\n");
  load_save();
  add_day();
  assert(days == 1);
  printf("Test: Tage auf 4 setzen, versuchen um 1 erhöhen was nicht geht, dann um 1 verringern.\n"
    "Sollten 3 Tage 7.50 Kosten sein\n");
  load_save();
  days = 4;
  get_and_save();
  load_save();
  printf("+1 Tag\n");
  add_day();
  printf("-1 Tag\n");
  load_save();
  rm_day();
  assert(days == 3);
  assert(value == 7.50);
  printf("Alles Tests bestanden!\n");

}


#endif