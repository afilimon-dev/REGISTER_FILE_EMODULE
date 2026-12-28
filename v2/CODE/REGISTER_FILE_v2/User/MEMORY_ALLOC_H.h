#ifndef MEMORY_ALLOC_H
#define MEMORY_ALLOC_H

#include "debug.h"
// 1k = 0x400
// conform pdf flash ul incepe de la 0x0800_0000 + cod 
#define MEMORY_ADR 0x08001800

#define PAGN_N 256 // cate casute de cate 4 celule avem in fiecare kilo
                    // fata deversiuna de cealalta ca e dublu ca dimensiune
#define TOTAL_N (10*PAGN_N)

#define SEMN       0x5A5A  // semnul are 2 octeti doar ai lui
#define SEMNUL(i) (*(volatile uint16_t *)(ADRESA(i) + 2))   // marcajul din casuta i

#define ADRESA(i)  (MEMORY_ADR + 4 * (i))  // inmulti, ci x2 ca se pot sterge doar cate 2 octeti

#define CELULA(i) (*(volatile uint16_t *)ADRESA(i))  // ce se afla in casuta i

static uint16_t poz=0;  //urm poz libera

// functia verifica ultima celula scrisa si care e urm libera
static uint16_t flash_citire(void){
    for(uint16_t i=0;i<TOTAL_N;i++){
        uint16_t urm =(i+1)%TOTAL_N;
             if(SEMNUL(i) == SEMN && SEMNUL(urm) == 0xFFFF){
            poz=urm;
            if(CELULA(poz) == 0xFFFF)
                return CELULA(i);

            // curentul s-a oprit intre valoare si marcaj
            FLASH_Unlock();
            FLASH_ProgramHalfWord(ADRESA(poz) + 2, SEMN);
            FLASH_Lock();
            i=poz;
            poz=(poz+1)%TOTAL_N;
            return CELULA(i);
        }   
    }
    FLASH_Unlock();
    FLASH_ErasePage(ADRESA(0));
    FLASH_Lock();
    poz=0;
    return 0;
}

// scrie valoarea value si elibereaza mem
static void flash_scriere(uint16_t v){
    uint16_t urm = (poz+1) % TOTAL_N;

    FLASH_Unlock();
    // daca urmeaza o pagina noua o goleste din timp
    if(urm % PAGN_N == 0)
            FLASH_ErasePage(ADRESA(urm));
    FLASH_ProgramHalfWord(ADRESA(poz),v);
    FLASH_ProgramHalfWord(ADRESA(poz) + 2, SEMN);
    FLASH_Lock();
    poz=urm;
}

// imi spune ce val regasim intr un reg din cele 4
static uint8_t reg_citeste(uint16_t v, uint8_t addr){
    return ((v>>(4 * addr)) & 0x0F); //inmultim cu 2 ca fiecare registru ocupa cate 2 biti
}

// aici stergem locatia registrului unde dorim sa scriem
static uint16_t reg_scrie(uint16_t regs, uint8_t addr, uint8_t val){
    regs &= ~(0x0F<<(4 * addr)); // golim locatia la adresa unde dorim sa bagam
    regs |= (val & 0x0F) << (4 * addr);
    return regs;
}

#endif