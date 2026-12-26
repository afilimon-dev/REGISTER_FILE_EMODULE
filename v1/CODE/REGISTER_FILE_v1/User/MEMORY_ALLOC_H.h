#ifndef MEMORY_ALLOC_H
#define MEMORY_ALLOC_H

#include "debug.h"
// 1k = 0x400
// conform pdf flash ul incepe de la 0x0800_0000 + cod 
#define MEMORY_ADR 0x08001800

#define PAGN_N 512 // cate casute de cate 2 celule avem in fiecare kilo
#define TOTAL_N (10*PAGN_N)

#define SEMN       0xA500  //noi salvam in prima partea e a octetului iar cu asta
                          // vedem daca avem ceva salvat verificand daca avem A5 in a doua parte
#define ADRESA(i)  (MEMORY_ADR + 2 * (i))  // inmulti, ci x2 ca se pot sterge doar cate 2 octeti

#define CELULA(i) (*(volatile uint16_t *)ADRESA(i))  // ce se afla in casuta i

static uint16_t poz=0;  //urm poz libera

// functia verifica ultima celula scrisa si care e urm libera
static uint8_t flash_citire(void){
    for(uint16_t i=0;i<TOTAL_N;i++){
        uint16_t urm =(i+1)%TOTAL_N;
        if((CELULA(i) & 0xFF00) == SEMN && CELULA(urm) == 0xFFFF){
            poz=urm;
            return (uint8_t)CELULA(i);
        }
    }
    poz=0;
    return 0;
}

// scrie valoarea value si elibereaza mem
static void flash_scriere(uint8_t v){
    uint16_t urm = (poz+1) % TOTAL_N;

    FLASH_Unlock();
    // daca urmeaza o pagina noua o goleste din timp
    if(urm % PAGN_N == 0)
            FLASH_ErasePage(ADRESA(urm));
    FLASH_ProgramHalfWord(ADRESA(poz),SEMN | v);
    FLASH_Lock();
    poz=urm;
}

// imi spune ce val regasim intr un reg din cele 4
static uint8_t reg_citeste(uint8_t v, uint8_t addr){
    return ((v>>(2 * addr)) & 0x03); //inmultim cu 2 ca fiecare registru ocupa cate 2 biti
}

// aici stergem locatia registrului unde dorim sa scriem
static uint8_t reg_scrie(uint8_t regs, uint8_t addr, uint8_t val){
    regs &= ~(0x03<<(2 * addr)); // golim locatia la adresa unde dorim sa bagam
    regs |= (val & 0x03) << (2 * addr);
    return regs;
}

#endif