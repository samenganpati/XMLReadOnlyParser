# Memory Leak Report
valgrind --leak-check=full ./myApp 
==3626== Memcheck, a memory error detector
==3626== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==3626== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==3626== Command: ./myApp
==3626== HEAP SUMMARY:
==3626==     in use at exit: 0 bytes in 0 blocks
==3626==   total heap usage: 574 allocs, 574 frees, 120,431 bytes allocated
==3626== 
==3626== All heap blocks were freed -- no leaks are possible
==3626== 
==3626== For lists of detected and suppressed errors, rerun with: -s
==3626== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)