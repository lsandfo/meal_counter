#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>


#define SAVE "/home/lsandfo/.meal_counter"

#define PRICE 2.50
#define BF_SIZE 12

#ifndef VERSION
#define VERSION "unknwon_build"
#endif


char buffer[BF_SIZE];
FILE* save_file;

unsigned int days = 0;
float value = 0 ;
char date[11] = "1970.01.01";


// get_date speichert das aktuelle Datum nach YYYY.mm.dd in `date`
void get_date(){
  time_t tbuff = time(NULL);
  struct tm *now = localtime(&tbuff);
  strftime(date, 11, "%Y.%m.%d", now);
  
}


// load_save() läd die Werte aus dem savefile, oder bleibt bei den Standard Werten
void load_save(){
  if((save_file = fopen(SAVE, "r")) == NULL){
    printf("Noch kein Savefile gefunden. lege neues unter '%s' an\n", SAVE);
    get_date();
    return;
  }
  else{
    char buffer[64];
    if (fgets(buffer, sizeof(buffer), save_file ) == NULL ){
      printf("Savefile scheint leer zu sein. Nutze default werte!\n");
      return;
    }
    int results = sscanf(buffer,"%u;%f;%10s", &days, &value, date);
    if (results != 3){
      printf("Savefile konnte nicht korrekt gelesen werden!\n"
        "Nutze Default werte für fehlende Werte.\n");
    }

    fclose(save_file);
  } 
}

// get_and_save() berechnet den aktuellen Preis und speichert die Tage + Preis im savefile
void get_and_save(){
    save_file = fopen(SAVE, "w");
    value = days * PRICE;
    fprintf(save_file, "%u;%0.2f;%s", days, value, date);
    printf( "+---------+------------+\n"
            "| Tage    | %10u |\n"
            "+---------+------------+\n"
            "| Kosten  | %9.2f€ |\n"
            "+---------+------------+\n"
            "| Stand   | %10s |\n"
            "+---------+------------+\n", days, value, date);
    fclose(save_file);
}


// Tag addieren
void add_day(){
  char tmp[11];
  strcpy(tmp, date);
  get_date();
  if(strcmp(tmp,date) == 0){
    printf("Heute wurde bereits erhöht!\n");
  } else {
    days++;
  }
  get_and_save();
}

// Tag subtraieren
void rm_day(){
  days--;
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
	 "-a\t\tTag addieren\n"
	 "-m\t\tTag abziehen\n"
	 "-r\t\tDaten Resetten\n"
	 "-s NUM\t\tTag auf NUM setzen\n"
	 "-i\t\tDaten anzeigen\n"
	 "-v\t\tVersion anzeigen\n"
	 "Kein Arg\tEinen Tag addieren\n\n");
}

void get_version(){
  printf("Version: %s\n", VERSION);
}


// Main
int main(int argc, char** argv){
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
      get_date();
      get_and_save();
      break;
     
    case 'v':
      get_version();
    }

  }
  
  return 0;
}
