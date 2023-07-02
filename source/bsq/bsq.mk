bsq_c_folder := $(bsq_folder)c/
bsq_h_folder := $(bsq_folder)h/

bsq_c := $(wildcard $(bsq_c_folder)*.c)
bsq_h := $(wildcard $(bsq_h_folder)*.h)
bsq_o := $(patsubst $(bsq_c_folder)%.c, $(bsq_o_folder)%.o,\
         $(bsq_c))

$(bsq_o_folder):
	mkdir -p $@

$(bsq_o): $(bsq_o_folder)%.o: $(bsq_c_folder)%.c
	mkdir -p $(bsq_o_folder)
	$(compiler) $(warning_flags) -I$(bsq_h_folder) -I$(lib_h_folder) \
    -I$(malloc_h_folder) -c $< -o $@
