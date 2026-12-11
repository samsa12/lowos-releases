#include <stdint.h>
#define OUT(p,v) __asm__ volatile("outb %0,%1"::"a"((uint8_t)(v)),"Nd"((uint16_t)(p)))
static inline uint8_t inb(uint16_t p){uint8_t v;__asm__ volatile("inb %1,%0":"=a"(v):"Nd"(p));return v;}
static inline void waitio(void){OUT(0x80,0);}
static void putc(char c){unsigned n=1000000;while(!(inb(0x3fd)&32)&&--n){}OUT(0x3f8,c);}
static void puts(const char*s){while(*s){if(*s=='\n')putc('\r');putc(*s++);}}
static void hex(uint32_t x){const char*h="0123456789ABCDEF";puts("0x");for(int i=7;i>=0;i--)putc(h[(x>>(i*4))&15]);}
struct __attribute__((packed)) GDTE{uint16_t l,bl;uint8_t bm,a,g,bh;};
struct __attribute__((packed)) PTR{uint16_t l;uint32_t b;};
static struct GDTE gdt[3];static struct PTR gp;
extern void gdt_flush(uint32_t);extern void idt_load(uint32_t);extern void *isr_stub_table[48];
static void gset(int n,uint32_t b,uint32_t l,uint8_t a,uint8_t g){gdt[n].bl=b;gdt[n].bm=b>>16;gdt[n].bh=b>>24;gdt[n].l=l;gdt[n].g=((l>>16)&15)|(g&240);gdt[n].a=a;}
static struct __attribute__((packed)) IDTE{uint16_t l,s;uint8_t z,f;uint16_t h;}idt[256];
static struct PTR ip;
static volatile uint32_t ticks;
static uint8_t frames[131072] __attribute__((aligned(16)));
static uint32_t mem_kib;
static void pic_init(void){uint8_t a=inb(0x21),b=inb(0xa1);OUT(0x20,0x11);waitio();OUT(0xa0,0x11);waitio();OUT(0x21,0x20);waitio();OUT(0xa1,0x28);waitio();OUT(0x21,4);waitio();OUT(0xa1,2);waitio();OUT(0x21,1);waitio();OUT(0xa1,1);waitio();OUT(0x21,a&0xfc);OUT(0xa1,b|0xff);}
static void idt_set(unsigned n,uint32_t b){idt[n].l=b;idt[n].h=b>>16;idt[n].s=8;idt[n].z=0;idt[n].f=0x8e;}
static void pmm_reserve(uint64_t b,uint64_t n){uint64_t e=b+n;if(e<b||e>0x100000000ull)e=0x100000000ull;uint32_t x=b/4096,y=(e+4095)/4096;for(uint32_t f=x;f<y&&f<1048576;f++)frames[f>>3]|=1u<<(f&7);}
static int pmm_init(uint32_t info){for(uint32_t i=0;i<sizeof(frames);i++)frames[i]=255;mem_kib=0;if(!info)return 0;uint32_t total=*(uint32_t*)info;if(total<16||total>0x1000000)return 0;uint32_t o=8;while(o+8<=total){uint32_t*t=(uint32_t*)(info+o),type=t[0],sz=t[1];if(sz<8||o+sz>total)return 0;if(type==6&&sz>=16){uint32_t es=*(uint32_t*)(info+o+8);if(es<24)return 0;for(uint32_t q=o+16;q+es<=o+sz;q+=es){uint64_t b=*(uint64_t*)q,n=*(uint64_t*)(q+8);if(*(uint32_t*)(q+16)==1&&n){uint64_t e=b+n;if(e<b||e>0x100000000ull)e=0x100000000ull;uint64_t x=(b+4095)&~4095ull,y=e&~4095ull;for(uint64_t a=x;a<y;a+=4096){uint32_t f=a/4096;frames[f>>3]&=~(1u<<(f&7));}mem_kib+=(uint32_t)((y>x?y-x:0)/1024);}}}if(!type)break;o=(o+sz+7)&~7u;}pmm_reserve(0,0x200000);pmm_reserve(info,total);return mem_kib!=0;}
static void pit_init(uint32_t hz){if(hz<19)hz=19;if(hz>1000)hz=1000;uint32_t d=1193180/hz;OUT(0x43,0x36);OUT(0x40,d);OUT(0x40,d>>8);}
static const char keymap[128]={0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s','d','f','g','h','j','k','l',';','\'',0,0,'z','x','c','v','b','n','m',',','.','/',0,'*',0,' '};
void interrupt_dispatch(uint32_t v){if(v<32){puts("FATAL CPU exception ");hex(v);puts("\n");for(;;)__asm__ volatile("cli; hlt");}if(v==32)ticks++;else if(v==33){uint8_t c=inb(0x60);if(!(c&128)&&c<128&&keymap[c]){puts("KEYBOARD: ");putc(keymap[c]);puts("\n");}}if(v>=40)OUT(0xa0,0x20);if(v>=32)OUT(0x20,0x20);}
void kernel_main(uint32_t magic,uint32_t info){OUT(0x3f9,0);OUT(0x3fb,0x80);OUT(0x3f8,3);OUT(0x3f9,0);OUT(0x3fb,3);OUT(0x3fa,0xc7);OUT(0x3fc,0x0b);if(magic!=0x36d76289){puts("ERROR: invalid Multiboot2 magic\n");return;}puts("LOWOS-I686-STAGE1: BOOT OK\n");gp.l=sizeof(gdt)-1;gp.b=(uint32_t)gdt;gset(0,0,0,0,0);gset(1,0,0xffffffff,0x9a,0xcf);gset(2,0,0xffffffff,0x92,0xcf);gdt_flush((uint32_t)&gp);puts("GDT: OK\n");for(unsigned i=0;i<256;i++){idt[i].l=idt[i].h=0;idt[i].s=8;idt[i].z=0;idt[i].f=0x8e;}for(unsigned i=0;i<48;i++)idt_set(i,(uint32_t)isr_stub_table[i]);ip.l=sizeof(idt)-1;ip.b=(uint32_t)idt;idt_load((uint32_t)&ip);pic_init();puts("IDT: OK\n");if(pmm_init(info)){puts("PMM: OK usable KiB=");hex(mem_kib);puts("\n");}else puts("PMM: WARNING memory map unavailable\n");pit_init(100);OUT(0x21,inb(0x21)&~2);puts("PIT: configured 100 Hz\nKEYBOARD: PS/2 IRQ1 enabled\n");__asm__ volatile("sti");while(ticks<3)__asm__ volatile("hlt");puts("PIT: IRQ0 ticks observed\nLOWOS-I686-STAGE1: READY\n");for(;;)__asm__ volatile("hlt");}
