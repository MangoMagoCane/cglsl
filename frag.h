#ifndef FRAG_H

#include "Hal/types.h"
#include "Hal/macros.h"

#include "cglm/cglm.h"
#include "cglm/struct.h"

#define uniform

typedef struct dll_var
{
    cc8 *Symbol;
    void *Var;
}
dll_var;

#define FRAG_H
#endif
