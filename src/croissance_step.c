//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"

// code des fonctions exportées


t_arbre_step createTreeStep(float x, float y, int seed)
{
    t_arbre_step t;

    t.arbre = createTree(x, y, seed);       
    t.bourgeons = createEmptyQueue();        
    enqueue(&t.bourgeons, t.arbre.pied);    
    t.saison = 0;                           

    return t;                                
}


void growTreeStep(t_arbre_step *t)
{
    t_queue G = createEmptyQueue();                      
    t->saison++;                                         

    while (!isEmptyQueue(t->bourgeons))                  
    {
        t_rameau *b = dequeue(&t->bourgeons);           

        if (canGrow(95))                                 
        {
            int n = howManyBranches(70, 25);            
            growBud(&t->arbre, b, n, t->saison);         
            for (int i = 0; i < b->nb_fils; i++)        
            {
                enqueue(&G, b->p_fils[i]);
            }
        }
        else
        {
            enqueue(&G, b);                              
        }
    }

    t->bourgeons = G;                                   
}


void clearBuds(t_arbre_step *t)
{
    while (!isEmptyQueue(t->bourgeons))
    {
        dequeue(&t->bourgeons);
    }
}