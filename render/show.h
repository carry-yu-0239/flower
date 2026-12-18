// The red thread
#include "opening.h"
#include "ritual.h"
#include "crossing.h"
#include "end.h"
void render(){
 if(t<at(32))intro();
 else if(t<at(192))voyage();
 else if(t<at(296))blossom(false);
 else if(t<at(328))transit();
 else if(t<at(424))crossing();
 else if(t<at(464))blossom(true);
 else if(t<at(528))ascent();
 else if(t<at(592))coronation();
 else epilogue();
}
