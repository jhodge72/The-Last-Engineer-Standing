/* The Last Engineer Standing - standard C11 terminal RPG */
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

static bool input(char *s, size_t n) {
    if (!fgets(s, n, stdin)) return false;
    if (!strchr(s, '\n')) { int ch; while ((ch=getchar())!='\n' && ch!=EOF) {} }
    s[strcspn(s,"\r\n")]=0; return true;
}
static int cap(int x) { return x>100 ? 100 : x; }
int main(void) {
    char c[80];
    const char *names[]={"Engineer's Home","City Streets","Supply Warehouse","Electrical Substation","Power Control Center"};
    const char *art[]={"     /\\\n    /  \\     [!]\n   /____\\\n   | [] |\n   | __ |", "  |#|   |##|   |#|\n  |#|   |##|   |#|\n  |_|___|__|___|_|\n       /    \\", "  +-------------+\n  | [ ] [ ] [ ] |\n  |=============|\n  | [F] [ ] [+] |\n  +-------------+", "      /\\\n     /==\\\n    /|  |\\\n   /_|__|_\\\n     |  |", "  +-------------+\n  |  [ OFFLINE ] |\n  |  o  o  o    |\n  |  [ START ]  |\n  +-------------+"};
    for (;;) {
        printf("=== THE LAST ENGINEER STANDING ===\n1. Start\n0. Quit\n> ");
        if (!input(c,sizeof c)||!strcmp(c,"0")) return 0;
        if (strcmp(c,"1")) { puts("Invalid choice."); continue; }
        int room=0,hp=100,energy=100;
        bool tools=false,light=false,card=false,fuse=false,kit=false,kitFound=false,alley=false,win=false,over=false;
        while (!over && !win) {
            printf("\n%s\n%s\nHP: %d  Energy: %d\n",names[room],art[room],hp,energy);
            switch(room) {
                case 0: puts("1. Collect tools\n2. Collect flashlight\n3. Read emergency alert\n4. Leave home"); break;
                case 1: puts("1. Talk to civilian\n2. Explore alley\n4. Enter warehouse"); break;
                case 2: puts("1. Search shelves\n2. Open medical cabinet\n4. Enter substation"); break;
                case 3: puts("1. Examine equipment\n2. Solve repair puzzle"); break;
                case 4: puts("1. Run diagnostic and restore power\n2. Activate without diagnostic"); break;
            }
            printf("i. Inventory / use kit\nq. Abandon mission\n> ");
            if (!input(c,sizeof c)) return 0;
            if (!strcmp(c,"q")) over=true;
            else if (!strcmp(c,"i")) {
                printf("Tools: %d Flashlight: %d Card: %d Fuse: %d First aid: %d\nUse first aid? (y/n) ",tools,light,card,fuse,kit);
                if (!input(c,sizeof c)) return 0;
                if (!strcmp(c,"y") && kit) { hp=cap(hp+25); kit=false; puts("Health restored."); }
            } else if (room==0) {
                if (!strcmp(c,"1")) { puts(tools?"Already collected.":"Tools collected."); tools=true; }
                else if (!strcmp(c,"2")) { puts(light?"Already collected.":"Flashlight collected."); light=true; }
                else if (!strcmp(c,"3")) puts("Emergency alert: city power is offline.");
                else if (!strcmp(c,"4")) { if(tools&&light) room++; else puts("Collect tools and flashlight first."); }
                else puts("Invalid choice.");
            } else if (room==1) {
                if (!strcmp(c,"1")) {
                    if (!card) { printf("Civilian: the substation is damaged. Help me? (y/n) "); if(!input(c,sizeof c)) return 0; if(!strcmp(c,"y")) energy=cap(energy+10); card=true; puts("Access card received."); }
                    else puts("Civilian: head to the warehouse.");
                } else if (!strcmp(c,"2")) { if(!alley){hp-=20;alley=true;puts("Debris costs 20 HP.");}else puts("Alley already explored."); }
                else if (!strcmp(c,"4")) { if(card) room++; else puts("Find an access card first."); }
                else puts("Invalid choice.");
            } else if (room==2) {
                if (!strcmp(c,"1")) { puts(fuse?"Already collected.":"Replacement fuse collected."); fuse=true; }
                else if (!strcmp(c,"2")) { if(!kitFound){kit=true;kitFound=true;puts("First-aid kit collected.");}else puts("Cabinet empty."); }
                else if (!strcmp(c,"4")) { if(fuse) room++; else puts("Find the fuse first."); }
                else puts("Invalid choice.");
            } else if (room==3) {
                if (!strcmp(c,"1")) puts("Simulated equipment needs a replacement fuse.");
                else if (!strcmp(c,"2")) { printf("Ohm's law: 12 V / 4 ohms = ? (amps)\n> "); if(!input(c,sizeof c)) return 0; if(!strcmp(c,"3")&&tools&&fuse){fuse=false;room++;puts("Correct. Simulated repair complete.");}else{energy-=10;puts("Incorrect. Lost 10 energy.");} }
                else puts("Invalid choice.");
            } else if (room==4) {
                if (!strcmp(c,"1")&&card){puts("Diagnostic passed.");win=true;}
                else if (!strcmp(c,"2")) over=true;
                else puts("Invalid choice.");
            }
            if(hp<=0||energy<=0) over=true;
        }
        puts(win?"VICTORY: City power restored!":"GAME OVER: City remains dark.");
    }
}
