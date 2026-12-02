// Multi Expression Programming library example
// Manually create a chromosome that stores the Feynman formula I.6.2a; f(x)= e(-x^2/2)/sqrt(2pi)
// No evolution! Just creation and evaluation of a single chromosome!
// Data are taken from I.6.2a.10.txt
//-----------------------------------------------------------------
// 
// https://mepx.org
// https://github.com/mepx
// 
// Author: Mihai Oltean, mihai.oltean@gmail.com
// License: MIT
// 
// last update on 2026.12.02.0
//-----------------------------------------------------------------
#include "libmep.h"
//-----------------------------------------------------------------
t_mep mep;
//-----------------------------------------------------------------
int main(void)
{
	printf("libmep version = %s\n", mep.get_version());

	t_mep_data* training_data = mep.get_training_data_ptr(); // store objects in some local variables for easier access

	t_mep_constants* mep_constants = mep.get_constants_ptr();
	mep_constants->set_constants_type(MEP_CONSTANTS_USER_DEFINED);
	mep_constants->set_num_user_defined_constants(3);

	mep_constants->set_constants_double(0, 0);
	mep_constants->set_constants_double(1, 1);
	mep_constants->set_constants_double(2, 3.14159265);//pi

	t_mep_chromosome c;
	c.allocate_memory(12, 1, true, mep_constants,
		1, 0, MEP_PROBLEM_REGRESSION, MEP_REGRESSION_MEAN_ABSOLUTE_ERROR, NULL, MEP_DATA_DOUBLE);

	c.set_gene(0, 1, 0, 0, 0, 0);// constant 0
	c.set_gene(1, 2, 0, 0, 0, 0);// constant 1
	c.set_gene(2, 3, 0, 0, 0, 0);// constant pi
	c.set_gene(3, 0, 0, 0, 0, 0);// variable 0
	c.set_gene(4, MEP_OP_MULTIPLICATION, 3, 3, 0, 0);// x0*x0
	c.set_gene(5, MEP_OP_SUBTRACTION, 0, 4, 0, 0);// -x0*x0
	c.set_gene(6, MEP_OP_ADDITION, 1, 1, 0, 0);// 2
	c.set_gene(7, MEP_OP_DIVISION, 5, 6, 0, 0);// -x0*x0/2
	c.set_gene(8, MEP_OP_EXP, 7, 0, 0, 0);// e(-x0*x0/2)
	c.set_gene(9, MEP_OP_MULTIPLICATION, 6, 2, 0, 0);// 2pi
	c.set_gene(10, MEP_OP_SQRT, 9, 0, 0, 0);// sqrt(2pi)
	c.set_gene(11, MEP_OP_DIVISION, 8, 10, 0, 0);// e(-x0*x0/2)/sqrt(2pi)
	
	unsigned int index_best_genes[1];
	index_best_genes[0] = 11;
	c.set_index_best_genes(index_best_genes);
	 printf("Program latex = \n%s\n", c.to_Latex_code(LIBMEP_VERSION));

// take the input data from the https://github.com/mepx/libmep/tree/master/data folder
	if (!training_data->from_tabular_file("c:/mihai/Dropbox/mep/mepx-data-projects/Feynman AI/data/I.6.2a.10.txt", ' ', '.', 10)) {
		printf("Cannot load training data! Please make sure that the path to file is correct!\n");
		printf("Press Enter...\n");
		getchar();
		return 1;
	}
	
	double total_error;
	
	 double error_per_output[1];
	if (c.compute_regression_error_on_data(*training_data, error_per_output, total_error, mep_absolute_error_double, mep_absolute_error_long_long)){
		printf("\nFinal error = %0.14lf\n", total_error);
	}
	else
		printf("Error evaluating chromosome!\n");	

	printf("Press Enter...");
	
	getchar();

	return 0;
}
//-----------------------------------------------------------------
