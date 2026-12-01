# Laying out a module's export block

Every libc module puts its interface in `export public { ... }` (and, when it
has one, `export private { ... }`). One order across modules makes the `.yc`
sources read the same way. The generated C header puts the `constexpr`
constants first in any case (as `#define`s); types, variables and functions
follow the block's order. This is a convention, not a rule the
compiler checks: declarations depend on each other in both directions (see
*Exceptions*), and `tcc -format` never reorders tokens.

## The order

Inside each export block, in this order:

1. **Re-exports**: `import M: a, b;`, `import M.part *;`. The reader sees
   first what comes from elsewhere.
2. **Types**: `typedef`, `struct`, `union`, `enum`, forward declarations
   (`struct regex_program;`).
3. **Constants**: `constexpr`, in groups. Each group starts with a comment
   naming what it is for (`/* access() */`, `/* regcomp's flags */`), so a
   constant still points at its function even though the two are apart.
4. **Variables**: `environ`, `optarg`, `sys_siglist`.
5. **Functions**: in topic sections headed `/* --- files --- */`. An `alias`
   goes next to the function it renames, or where that function would be.

Leave out a level the module does not have. Inside a level, group by topic,
not alphabetically.

```c
export public {
  import syscalls: close, write, lseek;   /* 1. re-exports */

  typedef long regoff_t;                  /* 2. types */
  typedef struct { regoff_t rm_so, rm_eo; } regmatch_t;

  /* regcomp's flags */                   /* 3. constants */
  constexpr int REG_EXTENDED = 1;
  constexpr int REG_ICASE = 2;

  char **environ;                         /* 4. variables */

  /* --- processes --- */                 /* 5. functions */
  pid_t getpid(void);
  alias int putc(int c, inout FILE *fp) = fputc;
}
```

## Exceptions

A declaration that needs one from a later level goes after it, with a
one-line comment saying why. For example, in `signal.yc`:

```c
  typedef void (*?sighandler_t)(int);
  /* after sighandler_t: these constants have its type */
  constexpr sighandler_t SIG_DFL = unsafe_cast<fn(sighandler_t)>(0);
```

A type sized by a constant (`char name[L_tmpnam]`) takes that constant up
into the types level, the other way round.

Blocks of C declarations (`#pragma tcc c_begin` ... `c_end`) follow the same
order. Keep them to one block per level, not one block per function.

## Reference modules

`regex.yc` already follows this order. Before reordering another module,
make sure no other session has uncommitted edits in it.
