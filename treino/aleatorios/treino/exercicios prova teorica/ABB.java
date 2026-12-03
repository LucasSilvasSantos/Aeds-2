import.java.util.Scanner;


class No {
 No esq,dir;
 int nivel;
 int elemento;

     public  No ( int elemento){
 
     this.esq = esq;
     this.dir = dir;
     this.nivel = 1;
     this.elemento = elemento;

     }
    
  public void setNivel () {

  nivel = 1 + Math.max (getNivel (esq), getNivel(dir));


  }

 public static getNivel (No i){

  if (i == null){

return 0;

  }
else {

    return i.nivel;
}

 }
 
}

class ABB {
No raiz;
int desesq = 0; // - 2 
int incesq = 0 ; //-1
int equilibrado =0; // 0
int incdir = 0 ; // 1 
int desdir = 0; // +2

public class ABB (){
 raiz = null;

}

public void inserir (int x){

  raiz = inserir(x, raiz);
}

void inserir (int x, No i){
  if ( i == null){
 return new No (x);

  }

else if (x < i.elemento){
  i.esq = inserir(x,i.esq);

}
else if (x > i.elemento){
  i.dir = inserir(x,i.dir);

}

 else {

 return i;

 }

}

int fatordebalanceamento (No i ){
return No.getnivel(i.dir) - No.getnivel(i.esq);

}

 int contar (No i) {
        if (fatordebalanceamento(i) < 0) {
            if (fatordebalanceamento(i.esq) = 0) {
                incesq ++;
            } else {
                desesq ++ 
            }
        } else {
             else if (fatordebalanceamento(i.dir) = 1 ) {
                incdir ++;
            } else if  {
                desdir ++;
            }
        }
    }


}




public static void main ( String [] args){
  Scanner sc = New Scanner (System.in);
    while(sc.hasNextInt()){
   int n =sc.nextInt();
   ABB arvore = new ABB ();
   for( int i = 0; i < n ; i ++){
       int chave = sc.nextInt();
       arvore.inserir(chave);
   }


    }





}