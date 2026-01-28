# concurrent and parallel sorting algorithms

CC = gcc
CFLAGS = -Wall -Wextra -O2 -pthread -I$(INCDIR)
LDFLAGS = -pthread -lm

# directories
SRCDIR = src
INCDIR = include

# source files
UTILS_SRC = $(SRCDIR)/utils.c
SEQ_BUBBLE_SRC = $(SRCDIR)/sequential_bubble.c
PAR_BUBBLE_SRC = $(SRCDIR)/parallel_bubble.c
SEQ_MERGE_SRC = $(SRCDIR)/sequential_merge.c
PAR_MERGE_SRC = $(SRCDIR)/parallel_merge.c
BENCHMARK_SRC = $(SRCDIR)/benchmark.c
ADVANCED_BENCHMARK_SRC = $(SRCDIR)/advanced_benchmark.c

# object files
UTILS_OBJ = utils.o
# objects compiled without mains for linking into benchmark
SEQ_BUBBLE_LIB_OBJ = seq_bubble_lib.o
PAR_BUBBLE_LIB_OBJ = par_bubble_lib.o
SEQ_MERGE_LIB_OBJ = seq_merge_lib.o
PAR_MERGE_LIB_OBJ = par_merge_lib.o

# executables
SEQ_BUBBLE = seq_bubble
PAR_BUBBLE = par_bubble
SEQ_MERGE = seq_merge
PAR_MERGE = par_merge
BENCHMARK = benchmark
ADVANCED_BENCHMARK = advanced_benchmark

# default target
all: $(SEQ_BUBBLE) $(PAR_BUBBLE) $(SEQ_MERGE) $(PAR_MERGE) $(BENCHMARK) $(ADVANCED_BENCHMARK)

# utils object file
$(UTILS_OBJ): $(UTILS_SRC) $(INCDIR)/utils.h
	$(CC) $(CFLAGS) -c $(UTILS_SRC) -o $(UTILS_OBJ)

# sequential Bubble Sort
$(SEQ_BUBBLE): $(SEQ_BUBBLE_SRC) $(UTILS_OBJ)
	$(CC) $(CFLAGS) $(SEQ_BUBBLE_SRC) $(UTILS_OBJ) -o $(SEQ_BUBBLE) $(LDFLAGS)

# parallel Bubble Sort
$(PAR_BUBBLE): $(PAR_BUBBLE_SRC) $(UTILS_OBJ)
	$(CC) $(CFLAGS) $(PAR_BUBBLE_SRC) $(UTILS_OBJ) -o $(PAR_BUBBLE) $(LDFLAGS)

# sequential Merge Sort
$(SEQ_MERGE): $(SEQ_MERGE_SRC) $(UTILS_OBJ)
	$(CC) $(CFLAGS) $(SEQ_MERGE_SRC) $(UTILS_OBJ) -o $(SEQ_MERGE) $(LDFLAGS)

# parallel Merge Sort
$(PAR_MERGE): $(PAR_MERGE_SRC) $(UTILS_OBJ)
	$(CC) $(CFLAGS) $(PAR_MERGE_SRC) $(UTILS_OBJ) -o $(PAR_MERGE) $(LDFLAGS)

# library objects (build sorting implementations without mains for benchmark)
$(SEQ_BUBBLE_LIB_OBJ): $(SEQ_BUBBLE_SRC) $(INCDIR)/utils.h
	$(CC) $(CFLAGS) -DSORT_LIB_ONLY -c $(SEQ_BUBBLE_SRC) -o $(SEQ_BUBBLE_LIB_OBJ)

$(PAR_BUBBLE_LIB_OBJ): $(PAR_BUBBLE_SRC) $(INCDIR)/utils.h
	$(CC) $(CFLAGS) -DSORT_LIB_ONLY -c $(PAR_BUBBLE_SRC) -o $(PAR_BUBBLE_LIB_OBJ)

$(SEQ_MERGE_LIB_OBJ): $(SEQ_MERGE_SRC) $(INCDIR)/utils.h
	$(CC) $(CFLAGS) -DSORT_LIB_ONLY -c $(SEQ_MERGE_SRC) -o $(SEQ_MERGE_LIB_OBJ)

$(PAR_MERGE_LIB_OBJ): $(PAR_MERGE_SRC) $(INCDIR)/utils.h
	$(CC) $(CFLAGS) -DSORT_LIB_ONLY -c $(PAR_MERGE_SRC) -o $(PAR_MERGE_LIB_OBJ)

# benchmark suite (requires all sorting implementations)
$(BENCHMARK): $(BENCHMARK_SRC) $(UTILS_OBJ) $(SEQ_BUBBLE_LIB_OBJ) $(PAR_BUBBLE_LIB_OBJ) $(SEQ_MERGE_LIB_OBJ) $(PAR_MERGE_LIB_OBJ)
	$(CC) $(CFLAGS) $(BENCHMARK_SRC) $(UTILS_OBJ) \
		$(SEQ_BUBBLE_LIB_OBJ) $(PAR_BUBBLE_LIB_OBJ) \
		$(SEQ_MERGE_LIB_OBJ) $(PAR_MERGE_LIB_OBJ) -o $(BENCHMARK) $(LDFLAGS)

# advanced benchmark suite (for comprehensive evaluation)
$(ADVANCED_BENCHMARK): $(ADVANCED_BENCHMARK_SRC) $(UTILS_OBJ) $(SEQ_BUBBLE_LIB_OBJ) $(PAR_BUBBLE_LIB_OBJ) $(SEQ_MERGE_LIB_OBJ) $(PAR_MERGE_LIB_OBJ)
	$(CC) $(CFLAGS) $(ADVANCED_BENCHMARK_SRC) $(UTILS_OBJ) \
		$(SEQ_BUBBLE_LIB_OBJ) $(PAR_BUBBLE_LIB_OBJ) \
		$(SEQ_MERGE_LIB_OBJ) $(PAR_MERGE_LIB_OBJ) -o $(ADVANCED_BENCHMARK) $(LDFLAGS)

# run individual tests
test-seq-bubble: $(SEQ_BUBBLE)
	./$(SEQ_BUBBLE) 10000

test-par-bubble: $(PAR_BUBBLE)
	./$(PAR_BUBBLE) 10000 4

test-seq-merge: $(SEQ_MERGE)
	./$(SEQ_MERGE) 100000

test-par-merge: $(PAR_MERGE)
	./$(PAR_MERGE) 100000 4

# run comprehensive benchmark
test-benchmark: $(BENCHMARK)
	./$(BENCHMARK)

# run advanced benchmark (recommended for coursework)
test-advanced: $(ADVANCED_BENCHMARK)
	./$(ADVANCED_BENCHMARK)

# run all tests
test: test-seq-bubble test-par-bubble test-seq-merge test-par-merge

# clean build artifacts
clean:
	rm -f $(UTILS_OBJ) $(SEQ_BUBBLE) $(PAR_BUBBLE) $(SEQ_MERGE) $(PAR_MERGE) $(BENCHMARK) $(ADVANCED_BENCHMARK)
	rm -f *.o $(SEQ_BUBBLE_LIB_OBJ) $(PAR_BUBBLE_LIB_OBJ) $(SEQ_MERGE_LIB_OBJ) $(PAR_MERGE_LIB_OBJ)

# rebuild everything
rebuild: clean all

# help
help:
	@echo "Sorting Algorithms - Makefile Commands"
	@echo "================================================"
	@echo "make              - Build all executables"
	@echo "make clean        - Remove all build artifacts"
	@echo "make rebuild      - Clean and rebuild"
	@echo "make test         - Run all individual tests"
	@echo "make test-benchmark - Run standard benchmark"
	@echo "make test-advanced  - Run advanced benchmark (RECOMMENDED)"
	@echo ""
	@echo "Individual executables:"
	@echo "  ./seq_bubble [size]           - Run sequential bubble sort"
	@echo "  ./par_bubble [size] [threads] - Run parallel bubble sort"
	@echo "  ./seq_merge [size]            - Run sequential merge sort"
	@echo "  ./par_merge [size] [threads]  - Run parallel merge sort"
	@echo "  ./benchmark                   - Run standard benchmark suite"
	@echo "  ./advanced_benchmark          - Run comprehensive benchmark suite"

.PHONY: all clean rebuild test test-seq-bubble test-par-bubble test-seq-merge test-par-merge test-benchmark test-advanced help