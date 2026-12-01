import java.util.*;


class No {
public int elemento;
public No esq, dir;
public int nivel ;

}


public No( int elemento, No esq, No dir, int nivel){

  this.elemento = elemento;
  this.esq = esq;
  this.dir = dir;
  this.nivel = nivel;

}



public void setNivel () {
this.nivel = 1 + Math.max(getnivel(esq), getnivel(dir));

}

public static int getnivel (No no){

 return (no == null) ? 0 : no.nivel;


}


public class Avl{

No raiz;
public Avl (){

  raiz = null ;



}




public void inserir ( int x){

return inserido (x , raiz);

}

public void inserido ( int x, No i){
  



}



}