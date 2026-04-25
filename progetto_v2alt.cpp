#include <omp.h>
#include <stdlib.h> 
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

bool isvowel(char ch) {
   return (ch == 'a') || (ch == 'e') ||(ch == 'i') ||(ch == 'o') ||(ch == 'u'); 
  }

int main (int argc, char * argv[]) 
{
  fstream myin,myout;

  // check file ingresso

  if (argc!=6) {
    cout << "Usage: ./a.out <sourcefile> <targetfile>\n"; //forse il check non è necessario, dato che gli mando dentro file che sono sicuro funzionino? Intanto che esperimento lo tengo
     exit(0);
    exit(0);
  }
  
  myin.open(argv[1],ios::in);
  if (myin.fail()) {
     cerr << "Il file " << argv[1] << " non esiste\n";  //vedi sopra
     exit(0);
  }

  //lettura lunghezza file ingresso + copia su array

  int length;
  if (myin) {
    myin.seekg (0, myin.end);
    length = myin.tellg(); //trova la lunghezza del file, da capire bene come funziona
    myin.seekg (0, myin.beg);
  }
  
  char a[length];
  myin.getline (a, length + 1) ; 
  //cout<<a[length-1]<<"\n";

  myin.close();

  // creazione di matrice di numero di colonne determinato 

  int nspaces = 0;
  for(int i=0; i<length; i++) { 
    if(a[i] == char(32)){
      nspaces++; // vedere se fare la cosa de n char ogni clmns parole per parallelizzare (forse vector mi può semplificare la vita?)
    }
  }
  //cout<<nspaces<<"\n";
  int nclmns = atoi(argv[3]);
  int nrows = (nspaces+1)/nclmns;
    if ((nrows%nclmns) != 0) {
      nrows++;
    }
  string b[nrows][nclmns];
  int k=0;
  for (int i=0; i<nrows; i++) {
    for (int j=0; j<nclmns; j++) {
      for (; a[k] != char(32) && k < length; k++) {
          b[i][j] += a[k];
      }
      k++;
    }
  }

  // classificazione parole in base a categorie 

  string vless_eq3[nspaces+1];
  string vmore3[nspaces+1];
  string lless6[nspaces+1];
  string lmore8[nspaces+1];
  string l6_8[nspaces+1];
  string num[nspaces+1];

  int l;
  int nv = 0;
  int nthreads = atoi(argv[4]);
  omp_set_num_threads(nthreads);
  double start=omp_get_wtime();

  #pragma omp parallel for private(nv,l)
  for (int i=0; i<nrows; i++) {
    //cout<<omp_get_thread_num()<<"\n";

    for (int j=0; j<nclmns; j++) {
      
      l = b[i][j].length();
      if (l < 6) {
        lless6[i*nclmns+j] = b[i][j];
      }
      else if (l > 8) {
        lmore8[i*nclmns+j]=b[i][j];
      }
      else {
        l6_8[i*nclmns+j]=b[i][j];
      }

      for (int x=0; x<l; x++){
        if(isvowel(b[i][j][x])){
          nv++;
        }
        else if(isalpha(b[i][j][x]) == false && isdigit(b[i][j][x])){ // verificare validità aggiungendo stringhe numeriche
          num[i*nclmns+j]=b[i][j];
          x=l;
        }
      }
      if(nv<=3){
        vless_eq3[i*nclmns+j]=b[i][j];
      }
      else{
        vmore3[i*nclmns+j]=b[i][j];
      }
      nv = 0;
    }
  }
  
  double end = omp_get_wtime();
  cout<<"Tempo di raggruppamento: "<<end-start<<"\n";

  //scrittura su file di output

  myout.open(argv[2],ios::out);
  int m;
  char title1[] = "PAROLE CON >3 VOCALI: " ;
  myout.write (title1, 22);
  for(int i=0; i<nspaces+1; i++){
    if(!vmore3[i].empty()){ 
      m = vmore3[i].length();
      for(int j=0; j<m; j++){
        myout.put(vmore3[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title2[] = "PAROLE CON <=3 VOCALI: " ;
  myout.write (title2, 23);
  for(int i=0; i<nspaces+1; i++){
    if(!vless_eq3[i].empty()){ 
      m = vless_eq3[i].length();
      for(int j=0; j<m; j++){
        myout.put(vless_eq3[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title3[] = "PAROLE LUNGHE <6 LETTERE: " ;
  myout.write (title3, 26);
  for(int i=0; i<nspaces+1; i++){
    if(!lless6[i].empty()){ 
      m = lless6[i].length();
      for(int j=0; j<m; j++){
        myout.put(lless6[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title4[] = "PAROLE LUNGHE >8 LETTERE: " ;
  myout.write (title4, 26);
  for(int i=0; i<nspaces+1; i++){
    if(!lmore8[i].empty()){ 
      m = lmore8[i].length();
      for(int j=0; j<m; j++){
        myout.put(lmore8[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title5[] = "PAROLE LUNGHE TRA 6 E 8 LETTERE: " ;
  myout.write (title5, 33);
  for(int i=0; i<nspaces+1; i++){
    if(!l6_8[i].empty()){ 
      m = l6_8[i].length();
      for(int j=0; j<m; j++){
        myout.put(l6_8[i][j]);
      }
      myout.put(char(32));
    }
  }

  char title6[] = "SEQUENZE NUMERICHE: " ;
  myout.write (title6, 20);
  for(int i=0; i<nspaces+1; i++){
    if(!num[i].empty()){ 
      m = num[i].length();
      for(int j=0; j<m; j++){
        myout.put(num[i][j]);
      }
      myout.put(char(32));
    }
  }
  
  //cout<<vless_eq3.at(n-3)<<"\n";
  //cout<<vmore3.at(0)<<"\n";
  myout.close();
  return 0;
}

