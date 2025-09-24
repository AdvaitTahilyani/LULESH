#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <iostream>
#include <iomanip>
#include "lulesh.h"

/* Helper function for converting strings to ints, with error checking */
template <typename IntT>
int StrToInt(const char *token, IntT *retVal)
{
    const char *c;
    char *endptr;
    const int decimal_base = 10;

    if (token == NULL)
        return 0;

    c = token;
    *retVal = strtol(c, &endptr, decimal_base);
    if ((endptr != c) && ((*endptr == ' ') || (*endptr == '\0')))
        return 1;
    else
        return 0;
}

static void PrintCommandLineOptions(char *execname, int myRank)
{
    if (myRank == 0)
    {

        CkPrintf("Usage: %s [opts]\n", execname);
        CkPrintf(" where [opts] is one or more of:\n");
        CkPrintf(" -q              : quiet mode - suppress all stdout\n");
        CkPrintf(" -i <iterations> : number of cycles to run\n");
        CkPrintf(" -s <size>       : length of cube mesh along side\n");
        CkPrintf(" -r <numregions> : Number of distinct regions (def: 11)\n");
        CkPrintf(" -b <balance>    : Load balance between regions of a domain (def: 1)\n");
        CkPrintf(" -c <cost>       : Extra cost of more expensive regions (def: 1)\n");
        CkPrintf(" -f <numfiles>   : Number of files to split viz dump into (def: (np+10)/9)\n");
        CkPrintf(" -p              : Print out progress\n");
        CkPrintf(" -v              : Output viz file (requires compiling with -DVIZ_MESH\n");
        CkPrintf(" -h              : This message\n");
        CkPrintf("\n\n");
    }
}

static void ParseError(const char *message, int myRank)
{
    if (myRank == 0)
    {
        CkPrintf("%s\n", message);
        CkAbort("Command line parse error");
    }
}

void ParseCommandLineOptions(int argc, char *argv[],
                             Int_t myRank, struct cmdLineOpts *opts)
{
    if (argc > 1)
    {
        int i = 1;

        while (i < argc)
        {
            int ok;
            /* -i <iterations> */
            if (strcmp(argv[i], "-i") == 0)
            {
                if (i + 1 >= argc)
                {
                    ParseError("Missing integer argument to -i", myRank);
                }
                ok = StrToInt(argv[i + 1], &(opts->its));
                if (!ok)
                {
                    ParseError("Parse Error on option -i integer value required after argument\n", myRank);
                }
                i += 2;
            }
            /* -s <size, sidelength> */
            else if (strcmp(argv[i], "-s") == 0)
            {
                if (i + 1 >= argc)
                {
                    ParseError("Missing integer argument to -s\n", myRank);
                }
                ok = StrToInt(argv[i + 1], &(opts->nx));
                if (!ok)
                {
                    ParseError("Parse Error on option -s integer value required after argument\n", myRank);
                }
                i += 2;
            }
            /* -r <numregions> */
            else if (strcmp(argv[i], "-r") == 0)
            {
                if (i + 1 >= argc)
                {
                    ParseError("Missing integer argument to -r\n", myRank);
                }
                ok = StrToInt(argv[i + 1], &(opts->numReg));
                if (!ok)
                {
                    ParseError("Parse Error on option -r integer value required after argument\n", myRank);
                }
                i += 2;
            }
            /* -f <numfilepieces> */
            else if (strcmp(argv[i], "-f") == 0)
            {
                if (i + 1 >= argc)
                {
                    ParseError("Missing integer argument to -f\n", myRank);
                }
                ok = StrToInt(argv[i + 1], &(opts->numFiles));
                if (!ok)
                {
                    ParseError("Parse Error on option -f integer value required after argument\n", myRank);
                }
                i += 2;
            }
            /* -p */
            else if (strcmp(argv[i], "-p") == 0)
            {
                opts->showProg = 1;
                i++;
            }
            /* -q */
            else if (strcmp(argv[i], "-q") == 0)
            {
                opts->quiet = 1;
                i++;
            }
            else if (strcmp(argv[i], "-b") == 0)
            {
                if (i + 1 >= argc)
                {
                    ParseError("Missing integer argument to -b\n", myRank);
                }
                ok = StrToInt(argv[i + 1], &(opts->balance));
                if (!ok)
                {
                    ParseError("Parse Error on option -b integer value required after argument\n", myRank);
                }
                i += 2;
            }
            else if (strcmp(argv[i], "-c") == 0)
            {
                if (i + 1 >= argc)
                {
                    ParseError("Missing integer argument to -c\n", myRank);
                }
                ok = StrToInt(argv[i + 1], &(opts->cost));
                if (!ok)
                {
                    ParseError("Parse Error on option -c integer value required after argument\n", myRank);
                }
                i += 2;
            }
            /* -v */
            else if (strcmp(argv[i], "-v") == 0)
            {
#if VIZ_MESH
                opts->viz = 1;
#else
                ParseError("Use of -v requires compiling with -DVIZ_MESH\n", myRank);
#endif
                i++;
            }
            /* -h */
            else if (strcmp(argv[i], "-h") == 0)
            {
                PrintCommandLineOptions(argv[0], myRank);
                CkExit();
            }
            else
            {
                char msg[80];
                PrintCommandLineOptions(argv[0], myRank);
                sprintf(msg, "ERROR: Unknown command line argument: %s\n", argv[i]);
                ParseError(msg, myRank);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////

void VerifyAndWriteFinalOutput(Real_t elapsed_time,
                               Domain &locDom,
                               Int_t nx,
                               Int_t numRanks)
{
    // GrindTime1 only takes a single domain into account, and is thus a good way to measure
    // processor speed indepdendent of MPI parallelism.
    // GrindTime2 takes into account speedups from MPI parallelism.
    // Cast to 64-bit integer to avoid overflows.
    Int8_t nx8 = nx;
    Real_t grindTime1 = ((elapsed_time * 1e6) / locDom.cycle()) / (nx8 * nx8 * nx8);
    Real_t grindTime2 = ((elapsed_time * 1e6) / locDom.cycle()) / (nx8 * nx8 * nx8 * numRanks);

    Index_t ElemId = 0;
    CkPrintf("Run completed:\n");
    CkPrintf("   Problem size        =  %d\n", nx);
    CkPrintf("   Charm++ PEs         =  %d\n", numRanks);
    CkPrintf("   Iteration count     =  %d\n", locDom.cycle());
    CkPrintf("   Final Origin Energy =  %12.6e\n", locDom.e(ElemId));

    Real_t MaxAbsDiff = Real_t(0.0);
    Real_t TotalAbsDiff = Real_t(0.0);
    Real_t MaxRelDiff = Real_t(0.0);

    for (Index_t j = 0; j < nx; ++j)
    {
        for (Index_t k = j + 1; k < nx; ++k)
        {
            Real_t AbsDiff = FABS(locDom.e(j * nx + k) - locDom.e(k * nx + j));
            TotalAbsDiff += AbsDiff;

            if (MaxAbsDiff < AbsDiff)
                MaxAbsDiff = AbsDiff;

            Real_t RelDiff = AbsDiff / locDom.e(k * nx + j);

            if (MaxRelDiff < RelDiff)
                MaxRelDiff = RelDiff;
        }
    }

    // Quick symmetry check
    CkPrintf("   Testing Plane 0 of Energy Array on rank 0:\n");
    CkPrintf("        MaxAbsDiff   = %12.6e\n", MaxAbsDiff);
    CkPrintf("        TotalAbsDiff = %12.6e\n", TotalAbsDiff);
    CkPrintf("        MaxRelDiff   = %12.6e\n", MaxRelDiff);

    // Timing information
    CkPrintf("\nElapsed time         = %10.2f (s)\n", elapsed_time);
    CkPrintf("Grind time (us/z/c)  = %10.8f (per dom)  (%10.2f overall)\n",
             grindTime1, elapsed_time);
    CkPrintf("FOM                  = %10.2f (z/s)\n\n", 1000.0 / grindTime2);

    return;
}
