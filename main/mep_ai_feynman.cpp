// Multi Expression Programming library example
//-----------------------------------------------------------------
// Author: Mihai Oltean, mihai.oltean@gmail.com
// https://mepx.org
// https://github.com/mepx
// License: MIT
// last update on 2026.11.30
//-----------------------------------------------------------------
#include "libmep.h"
//-----------------------------------------------------------------
static int generation_index;
t_mep mep;
//-----------------------------------------------------------------
void on_generation(void)
{
	int run_index = mep.get_last_run_index();
	double error = mep.get_stats_ptr()->get_best_training_error(run_index, generation_index);
	printf("Run %d; Generation %d; Best error = %0.13lf\n", run_index, generation_index, error);
	generation_index++;
	if (generation_index % mep.get_parameters_ptr()->get_num_generations() == 0){
		generation_index = 0;
		//printf("Program C = \n%s\n", mep.program_as_C(run_index, true, training_data->get_data_matrix_as_double(), NULL));
		printf("Program latex = \n%s\n", mep.program_as_Latex(run_index));
	}
	
}
//-----------------------------------------------------------------
char data_path[] = "/Users/mihai/Documents/db/Dropbox/mep/mepx-data-projects/Feynman AI/data/";
//-----------------------------------------------------------------
void run_mep(const char* problem_name)
{
		t_mep_data* training_data = mep.get_training_data_ptr(); // store objects in some local variables for easier access
	char *file_name = new char[strlen(data_path) + strlen(problem_name) + 1];
	strcpy(file_name, data_path);
	strcat(file_name, problem_name);
	
	if (!training_data->from_tabular_file(file_name, ' ', '.', 10)) {
		printf("Cannot load training data %s! Please make sure that the path to file is correct!", file_name);
		printf("Press Enter...");
		getchar();
		return;
	}
		t_mep_functions* mep_functions = mep.get_functions_ptr();
		t_mep_parameters* mep_parameters = mep.get_parameters_ptr();
		t_mep_constants* mep_constants = mep.get_constants_ptr();
		mep_constants->set_constants_type(MEP_CONSTANTS_USER_DEFINED);
		mep_constants->set_num_user_defined_constants(4);
		
		mep_constants->set_constants_double(0, 0);
		mep_constants->set_constants_double(1, 1);
		mep_constants->set_constants_double(2, 3.14159265);//pi
		
		mep.init_enabled_variables();
		
		mep_functions->set_addition(true);
		mep_functions->set_subtraction(true);
		mep_functions->set_multiplication(true);
		mep_functions->set_division(true);
		mep_functions->set_sqrt(true);
		mep_functions->set_exp(true);
		mep_functions->set_ln(true);
		mep_functions->set_negate(true);
		
		mep_parameters->set_num_subpopulations(20);
		mep_parameters->set_subpopulation_size(200);
		mep_parameters->set_num_generations(500);
		mep_parameters->set_code_length(100);
		mep_parameters->set_problem_type(MEP_PROBLEM_REGRESSION);
		mep_parameters->set_random_subset_selection_size_percent(100);
		mep_parameters->set_num_threads(20);
		mep_parameters->set_error_measure(MEP_REGRESSION_MEAN_SQUARED_ERROR);
		mep_parameters->set_num_runs(10);
		mep_parameters->set_constants_probability(0.1);
		mep_parameters->set_variables_probability(0.4);
		mep_parameters->set_operators_probability(0.5);
		mep_parameters->set_mutation_probability(0.1);
		

		mep_parameters->set_random_seed(0);
		
		printf("Evolving ... \n");
		generation_index = 0;
		mep.start(on_generation, NULL, NULL);
		
		double training_error, validation_error, test_error, running_time;
		int run_index_best_training, run_index_best_validation, run_index_best_test, run_index_best_time, run_index_best_length;

		int code_length;
	
		mep.get_stats_ptr()->get_best_error(training_error, run_index_best_training,
											 validation_error, run_index_best_validation,
											  test_error, run_index_best_test,
											  running_time, run_index_best_time,
											  code_length, run_index_best_length);
		

		printf("Best training error =%0.13lf\n", training_error);
		printf("Best program latex = \n%s\n", mep.program_as_Latex(run_index_best_training));
}
//-----------------------------------------------------------------
int main(void)
{
	printf("libmep version = %s\n", mep.get_version());

	run_mep("I.6.2a");
	
	printf("Press Enter...");
	
	getchar();

	return 0;
}
//-----------------------------------------------------------------
