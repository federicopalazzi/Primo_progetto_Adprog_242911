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

  string nvmenl[nspaces+1];
  string expodd[nspaces+1];
  string prodsum[nspaces+1];
  string sumless15[nspaces+1];


  int l;
  int nv = 0;
  int sum = 0;
  int prod = 1;
  bool num = false;
  int nthreads = atoi(argv[4]);
  int chunks = atoi(argv[5]);
  omp_set_num_threads(nthreads);
  double start=omp_get_wtime();

  #pragma omp parallel for firstprivate(nv,l,sum,num,prod) schedule(dynamic,chunks)
  for (int i=0; i<nrows; i++) {
    //cout<<omp_get_thread_num()<<"\n";
    

    for (int j=0; j<nclmns; j++) {
      
      l = b[i][j].length();
      for (int x=0; x<l; x++){
        if(isvowel(b[i][j][x])){
          nv++;
        }
        else if(isalpha(b[i][j][x]) == false && isdigit(b[i][j][x])){ // verificare validità aggiungendo stringhe numeriche
          sum += b[i][j][x]-'0';
          prod*= b[i][j][x]-'0';
          num = true; 
        }
      }
      if(num){
        if(sum < 15 && sum > 0 ){
          sumless15[i*nclmns+j] = b[i][j];
        }
        if(((prod+sum)/2)>250){
          prodsum[i*nclmns+j] = b[i][j];
        }
      }
      else{
        if(((l^nv)%2)!=0 ){
          expodd[i*nclmns+j] = b[i][j];
        }
        if(nv*2-l > 0){
          nvmenl[i*nclmns+j] = b[i][j];
        }
      }
      num = false;
      prod = 1;
      sum = 0;
      nv = 0;
    }
  }

  //ricordati di cambiare i titoli
  
  double end = omp_get_wtime();
  cout<<"Tempo di raggruppamento: "<<end-start<<"\n";

  //scrittura su file di output

  myout.open(argv[2],ios::out);
  int m;
  char title1[] = "PAROLE NELLE QUALI nv*2-l > 0: " ;
  myout.write (title1, 31);
  for(int i=0; i<nspaces+1; i++){
    if(!nvmenl[i].empty()){ 
      m = nvmenl[i].length();
      for(int j=0; j<m; j++){
        myout.put(nvmenl[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title2[] = "PAROLE DI l^nv DISPARI: " ;
  myout.write (title2, 24);
  for(int i=0; i<nspaces+1; i++){
    if(!expodd[i].empty()){ 
      m = expodd[i].length();
      for(int j=0; j<m; j++){
        myout.put(expodd[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title3[] = "NUMERI CON (prod+sum)/2 > 250: " ;
  myout.write (title3, 31);
  for(int i=0; i<nspaces+1; i++){
    if(!prodsum[i].empty()){ 
      m = prodsum[i].length();
      for(int j=0; j<m; j++){
        myout.put(prodsum[i][j]);
      }
      myout.put(char(32));
    }
  }
  myout.put('\n');myout.put('\n');

  char title4[] = "NUMERI CON SOMMA DEI SINGOLI TERMINI < 15: " ;
  myout.write (title4, 43);
  for(int i=0; i<nspaces+1; i++){
    if(!sumless15[i].empty()){ 
      m = sumless15[i].length();
      for(int j=0; j<m; j++){
        myout.put(sumless15[i][j]);
      }
      myout.put(char(32));
    }
  }
  
  
  //cout<<expodd.at(n-3)<<"\n";
  //cout<<vmore3.at(0)<<"\n";
  myout.close();
  return 0;
}

