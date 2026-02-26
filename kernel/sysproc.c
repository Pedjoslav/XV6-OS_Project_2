#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

int
sys_fork(void)
{
	return fork();
}

Skbdtt array_of_skbdtt[64];



int sysshm_open(void)
{
    char* name;//id
    struct proc* curproc=myproc();// cuvamo trenutni proces u memoriji, vracamo vrednost iz metode u promenljivu curproc
    if(argstr(0,&name)<0)//pretvaramo name u argument funkcije, ako nije strpao vraca -1 i ne mozemo da otvorimo proces
    {
    goto gasi;
    }
    if(strlen(name)==0)//ako je prazan string isto izlazi iz metode
        goto gasi;
    int i=0;// pravimo brojac
    
    for(;strncmp(array_of_skbdtt[i].name,name,9999);)//poredimo ascii velicinu da bi proverili jesu li isti name, kad nisu onda ulazi u while
    {
    if(!array_of_skbdtt[i].assigned||i==64)
        break;
    i++;        
    }
    if(array_of_skbdtt[i].assigned)
    {
        int j=0;
        while(j<curproc->array_of_skbdtt_brojac)//postoji objekat unutar liste
        {
            if(curproc->array_of_skbdtt[j]==i)//proveravamo da li indeks postoji unutar liste tj, da li je proces otvoren
            {
                goto skbd; ;//vraca kod skbd
			}
			j++;
        }
	

    curproc->array_of_skbdtt[curproc->array_of_skbdtt_brojac++]=i;//dodajemo na sledece prazno mesto unutar liste
    goto skbd;    
    }
    strncpy(array_of_skbdtt[i].name,name,500); //na objektu na i indeksu na listi stavljamo "name"
    array_of_skbdtt[i].assigned=1; //oznacili smo da je objekat napravljen 
    curproc->array_of_skbdtt[curproc->array_of_skbdtt_brojac++]=i; //dodajemo na sledece prazno mesto unutar liste



    skbd:
    return i;  //vraca id vec postojeceg objekta     

    gasi:
    return -1;//vraca -1 i time gasi metodu
}


int sysshm_trunc(void)
{    
    int skbdtt_index,size;//size je za ram bajtove
    if(argint(0,&skbdtt_index)<0||argint(1,&size)<0)//prvi arg index, drugi velicina, provera da li se nalazi unutar niza parametara nalazi makar jedan 
    {
        goto gasi2;
    }
    if(skbdtt_index>63&&skbdtt_index<0){
        goto gasi2;
    }
    if(size==0||array_of_skbdtt[skbdtt_index].size!=0||size>32*PGSIZE)
	//ako je velicina rama 0 ili ako objekat na tom indeksu ima velicinu ili 
	//ako je velicina veca od 32*page size jer svaki moze imati 32 strane
        goto gasi2;
    int broj_stranica=size/PGSIZE;//broj stranica unutar objekta
    if(broj_stranica*PGSIZE<size) //ovo radimo kako bi ga zaokruzili na veci broj jer je deljenje celobrojno zbog integera
        broj_stranica++;
    int i=0;
    while(i<broj_stranica)
    {
        array_of_skbdtt[skbdtt_index].pages[i]=kalloc();//pomocu kalloc-a alociramo stranicu na niz stranica unutar nekog objekta
        if(array_of_skbdtt[skbdtt_index].pages[i]==0){//proveravamo da li je strana u nizu stranica alocirana tj da li ima vrednost
        int j=0;
        while(j<i)//j sluzi za brisanje od pocetka
        	{
            kfree(array_of_skbdtt[i].pages[j]);//brise nam stranice koje smo prethodno ubacili ukoliko ima ostatak 
			//pri deljenju stranica tj ako ne mogu da stanu sve stranice koje smo hteli

            j++;
        	}
			goto gasi2;
		}
		
		i++;
    }
    array_of_skbdtt[skbdtt_index].size=PGSIZE*broj_stranica;//dodajemo velicinu na objekat unutar niza objekata

    gasi2:
    return -1;//vraca -1 i time gasi metodu

    return array_of_skbdtt[skbdtt_index].size;            
}

int sysshm_close(void){

    return 0;//ne stigoh dalje 
};

int sysshm_map(void){

    return 0;//ne stigoh dalje 
};

int
sys_exit(void)
{
	exit();
	return 0;  // not reached
}

int
sys_wait(void)
{
	return wait();
}

int
sys_kill(void)
{
	int pid;

	if(argint(0, &pid) < 0)
		return -1;
	return kill(pid);
}

int
sys_getpid(void)
{
	return myproc()->pid;
}

int
sys_sbrk(void)
{
	int addr;
	int n;

	if(argint(0, &n) < 0)
		return -1;
	addr = myproc()->sz;
	if(growproc(n) < 0)
		return -1;
	return addr;
}

int
sys_sleep(void)
{
	int n;
	uint ticks0;

	if(argint(0, &n) < 0)
		return -1;
	acquire(&tickslock);
	ticks0 = ticks;
	while(ticks - ticks0 < n){
		if(myproc()->killed){
			release(&tickslock);
			return -1;
		}
		sleep(&ticks, &tickslock);
	}
	release(&tickslock);
	return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
	uint xticks;

	acquire(&tickslock);
	xticks = ticks;
	release(&tickslock);
	return xticks;
}
