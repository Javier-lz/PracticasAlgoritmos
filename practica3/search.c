#include <stdio.h>
#include <stdlib.h>
#include "search.h"

PDICT init_dictionary(int size, char order){
    PDICT dic = (PDICT)malloc(sizeof(DICT)); //Crear diccionario 
    if(! dic)
        return NULL; 
    
    dic->size=size; 
    dic->order=order; 
    dic->n_data=0; 
    dic->table=(int * ) malloc(size*sizeof(int)); 
    if (!dic->table){
        free_dictionary(dic); 
        return NULL; 
    }
    return dic; 

}

void free_dictionary(PDICT pdict){

    if(pdict){
        free(pdict->table);
        free(pdict);
    }
}

int insert_dictionary(PDICT pdict, int key){
    int A=0, j, count=0;

    if (!pdict || key<0)
    {
        return ERR;
    }
    
    if (pdict->size == pdict->n_data)
    {
        return ERR;
    }
    
    pdict->table[pdict->n_data]=key;

    if (pdict->order == SORTED)
    {
        A=pdict->table[pdict->n_data];
        j= pdict->n_data -1;
        while (j>=0 && pdict->table[j]>A)
        {
            pdict->table[j+1]=pdict->table[j];
            j--;
            count++;
        }
        pdict->table[j+1]=A;
    }
    
    pdict->n_data++;

    return count;
}

int massive_insertion_dictionary(PDICT pdict, int *keys, int n_keys){
    int i, count=0, temp=0;

    if (!pdict || !keys || n_keys<0)
    {
        return ERR;
    }

    for ( i = 0; i < n_keys; i++)
    {
        temp=insert_dictionary(pdict, keys[i]);
        if(temp==ERR)
            return ERR;
        count=+temp;
    }
    
    return count;
}

int search_dictionary(PDICT pdict, int key, int *ppos, pfunc_search method){
    int count=0;
   

    if (!pdict || key<0 || !ppos || method==NULL)
    {
        return ERR;
    }
    count=method(pdict->table, 0, pdict->n_data-1, key,ppos);
    if (count==ERR)
        return ERR;

    return count;
}


int lin_search(int* table, int F, int L , int key, int*ppos){
    if(table==NULL || F<0 || L<0 || L<F || !ppos){
        return ERR; 
    }
    int i = F; 
    int count=0; 
    for (i=F;i<=L;i++){
        count++; 
        if(table[i]==key){
            *ppos=i; 
            return count;
        }
    }
    *ppos=NOT_FOUND;
    return count; 
}

int lin_auto_search(int *table, int F, int L, int key, int *ppos){
    int el_anterior;

    if(table==NULL || F<0 || L<0 || L<F || !ppos){
        return ERR; 
    }
    int i = F; 
    int count=0; 
    for (i=F;i<=L;i++){
        count++; 
        if(table[i]==key){
            *ppos=i; 
            if (i>0)
            {
                el_anterior= table[i-1];
                table[i-1]=key;
                table[i]=el_anterior;
            }
            return count;
        }
    }
    *ppos=NOT_FOUND;
    return count; 
}


int bin_search(int* table, int F, int L , int key, int*ppos){
    if(table==NULL || F<0 || L<0 || L<F || !ppos){
        return ERR; 
    }
    int count=0; 
    int l=F; 
    int r = L; 
    int m;  
    while (l<r){
        m = l +(r-l)/2; 
        count++;
        if(table[m]==key){
            *ppos=m; 
            return count;
        }
        else if ( table[m]<key){
            l=m+1; 

        }
        else{
            r=m; 
        }
    }
    *ppos=NOT_FOUND;
    return count; 
}