// Multi Expression Programming library
// Author: Mihai Oltean, mihai.oltean@gmail.com
// https://mepx.org
// https://github.com/mepx
// License: MIT
//-----------------------------------------------------------------
#include <math.h>
#include <errno.h>
#include <float.h>
//---------------------------------------------------------------------------
#include "mep_chromosome.h"
#include "mep_functions.h"
//---------------------------------------------------------------------------
bool t_mep_chromosome::evaluate(long long *inputs,
								long long *outputs,
								unsigned int &index_error_gene) const
{
	long long *eval_vect = new long long[max_index_best_genes + 1];

	for (unsigned int i = 0; i <= max_index_best_genes; i++){   // read the t_mep_chromosome from top to down
		// and compute the fitness of each expression by dynamic programming
		errno = 0;
		bool is_error_case = false;// division by zero, other errors
		switch (prg[i].op) {
		case  MEP_OP_ADDITION:  // +
			eval_vect[i] = eval_vect[prg[i].addr[0]] + eval_vect[prg[i].addr[1]];
			break;
		case  MEP_OP_SUBTRACTION:  // -
			eval_vect[i] = eval_vect[prg[i].addr[0]] - eval_vect[prg[i].addr[1]];
			break;
		case  MEP_OP_MULTIPLICATION:  // *
			eval_vect[i] = eval_vect[prg[i].addr[0]] * eval_vect[prg[i].addr[1]];
			break;
		case  MEP_OP_DIVISION:  //  /
			if (eval_vect[prg[i].addr[1]] == 0)
				is_error_case = true;
			else
				eval_vect[i] = eval_vect[prg[i].addr[0]] / eval_vect[prg[i].addr[1]];
			break;
		case MEP_OP_POWER:
			//eval_vect[i] = pow(eval_vect[prg[i].addr[0]], eval_vect[prg[i].addr[1]]);
			break;
		case MEP_OP_SQRT:

			break;
		case MEP_OP_EXP:


			break;
		case MEP_OP_POW10:
// this should work
			break;
		case MEP_OP_LN:

			break;
		case MEP_OP_LOG10:

			break;
		case MEP_OP_LOG2:

			break;
		case MEP_OP_FLOOR:

			break;
		case MEP_OP_CEIL:

			break;
		case MEP_OP_ABS:
			eval_vect[i] = llabs(eval_vect[prg[i].addr[0]]);
			break;
		case MEP_OP_INV:

			break;
		case MEP_OP_NEGATE:
			eval_vect[i] = -eval_vect[prg[i].addr[0]];
			break;
		case MEP_OP_X2:
			eval_vect[i] = eval_vect[prg[i].addr[0]] * eval_vect[prg[i].addr[0]];
			break;
		case MEP_OP_MIN:
			eval_vect[i] = eval_vect[prg[i].addr[0]] < eval_vect[prg[i].addr[1]] ? eval_vect[prg[i].addr[0]] : eval_vect[prg[i].addr[1]];
			break;
		case MEP_OP_MAX:
			eval_vect[i] = eval_vect[prg[i].addr[0]] > eval_vect[prg[i].addr[1]] ? eval_vect[prg[i].addr[0]] : eval_vect[prg[i].addr[1]];
			break;

		case MEP_OP_SIN:

			break;
		case MEP_OP_COS:

			break;
		case MEP_OP_TAN:

			break;

		case MEP_OP_ASIN:

			break;
		case MEP_OP_ACOS:

			break;
		case MEP_OP_ATAN:

			break;
		case MEP_OP_IF_A_L0_B_C:
			eval_vect[i] = eval_vect[prg[i].addr[0]] < 0 ? eval_vect[prg[i].addr[1]] : eval_vect[prg[i].addr[2]];
			break;
		case MEP_OP_IF_A_L_B_C_D:
			eval_vect[i] = eval_vect[prg[i].addr[0]] < eval_vect[prg[i].addr[1]] ? eval_vect[prg[i].addr[2]] : eval_vect[prg[i].addr[3]];
			break;
		case MEP_OP_IF_A_OR_B_CD:
			eval_vect[i] = eval_vect[prg[i].addr[0]] < 0 || eval_vect[prg[i].addr[1]] < 0 ? eval_vect[prg[i].addr[2]] : eval_vect[prg[i].addr[3]];
			break;
		case MEP_OP_IF_A_XOR_B_CD:
			eval_vect[i] = eval_vect[prg[i].addr[0]] < 0 != eval_vect[prg[i].addr[1]] < 0 ? eval_vect[prg[i].addr[2]] : eval_vect[prg[i].addr[3]];
			break;
		case MEP_OP_FMOD:
			if (eval_vect[prg[i].addr[1]] == 0)
				is_error_case = true;
			else
				eval_vect[i] = eval_vect[prg[i].addr[0]] % eval_vect[prg[i].addr[1]];
			break;
		case MEP_OP_INPUTS_AVERAGE:
			eval_vect[i] = 0;
			break;
		case MEP_OP_NUM_INPUTS:
			eval_vect[i] = 0;
			break;

		default:  // a variable
			if (prg[i].op < (int)num_total_variables)
				eval_vect[i] = inputs[prg[i].op];
			else
				eval_vect[i] = long_constants[prg[i].op - num_total_variables];
			break;
		}
		if (errno || is_error_case) {
			delete[] eval_vect;
			index_error_gene = i;
			return false;
		}
	}
	for (unsigned int o = 0; o < num_program_outputs; o++)
		outputs[o] = eval_vect[index_best_genes[o]];
	
	delete[] eval_vect;
	errno = 0;
	return true;
}
//---------------------------------------------------------------------------
void t_mep_chromosome::compute_eval_matrix(
										unsigned int num_training_data,
			long long **cached_variables_eval_matrix,
			unsigned int num_actual_variables,
												  unsigned int * actual_enabled_variables,
			int *line_of_constants, long long ** eval_double,
										   t_seed & seed)
{
	//	bool is_error_case;  // division by zero, other errors

	for (unsigned int i = 0; i < code_length; i++){   // read the t_mep_chromosome from top to down
		// and compute the fitness of each expression by dynamic programming
		errno = 0;
		long long *arg1, *arg2, *arg3, *arg4;
		long long *eval = eval_double[i];
		//int num_training_data = mep_dataset->get_num_rows();

		if (prg[i].op < 0) {// an operator
			if (prg[prg[i].addr[0]].op >= 0)
				if (prg[prg[i].addr[0]].op < (int)num_total_variables)
					arg1 = cached_variables_eval_matrix[prg[prg[i].addr[0]].op];
				else
					arg1 = eval_double[line_of_constants[prg[prg[i].addr[0]].op - num_total_variables]];
			else
				arg1 = eval_double[prg[i].addr[0]];

			if (prg[prg[i].addr[1]].op >= 0)
				if (prg[prg[i].addr[1]].op < (int)num_total_variables)
					arg2 = cached_variables_eval_matrix[prg[prg[i].addr[1]].op];
				else
					arg2 = eval_double[line_of_constants[prg[prg[i].addr[1]].op - num_total_variables]];
			else
				arg2 = eval_double[prg[i].addr[1]];

			if (prg[prg[i].addr[2]].op >= 0)
				if (prg[prg[i].addr[2]].op < (int)num_total_variables)
					arg3 = cached_variables_eval_matrix[prg[prg[i].addr[2]].op];
				else
					arg3 = eval_double[line_of_constants[prg[prg[i].addr[2]].op - num_total_variables]];
			else
				arg3 = eval_double[prg[i].addr[2]];

			if (prg[prg[i].addr[3]].op >= 0)
				if (prg[prg[i].addr[3]].op < (int)num_total_variables)
					arg4 = cached_variables_eval_matrix[prg[prg[i].addr[3]].op];
				else
					arg4 = eval_double[line_of_constants[prg[prg[i].addr[3]].op - num_total_variables]];
			else
				arg4 = eval_double[prg[i].addr[3]];
		}
		else {
			arg1 = arg2 = arg3 = arg4 = NULL; // just to silence some compiler warnings
		}

		switch (prg[i].op) {
		case  MEP_OP_ADDITION: {  // +
			for (unsigned int k = 0; k < num_training_data; k++) {
				eval[k] = arg1[k] + arg2[k];
			}
		}
			break;
		case  MEP_OP_SUBTRACTION: {  // -
			for (unsigned int k = 0; k < num_training_data; k++) {
				eval[k] = arg1[k] - arg2[k];
			}
		}
			break;
		case  MEP_OP_MULTIPLICATION: {  // *
			for (unsigned int k = 0; k < num_training_data; k++) {
				eval[k] = arg1[k] * arg2[k];
			}
		}
			break;
		case  MEP_OP_DIVISION:  //  /
			for (unsigned int k = 0; k < num_training_data; k++)
				if (arg2[k] == 0) {
					prg[i].op = (int)actual_enabled_variables[mep_unsigned_int_rand(seed, 0, num_actual_variables)];   // the gene is mutated into a terminal, I can also put a constant here!!!!!!!!!!!!!!!
					break;
				}
				else {
					eval[k] = arg1[k] / arg2[k];
				}
			break;

		case MEP_OP_ABS:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = llabs(arg1[k]);
			break;
		case MEP_OP_INV:

			break;
		case MEP_OP_NEGATE:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = -arg1[k];
			break;
		case MEP_OP_X2:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] * arg1[k];
			
			break;
		case MEP_OP_MIN:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] < arg2[k] ? arg1[k] : arg2[k];
			break;
		case MEP_OP_MAX:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] > arg2[k] ? arg1[k] : arg2[k];
			break;

		case MEP_OP_IF_A_L0_B_C:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] < 0 ? arg2[k] : arg3[k];
			break;
		case MEP_OP_IF_A_L_B_C_D:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] < arg2[k] ? arg3[k] : arg4[k];
			break;
		case MEP_OP_IF_A_OR_B_CD:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] < 0 || arg2[k] < 0 ? arg3[k] : arg4[k];
			break;
		case MEP_OP_IF_A_XOR_B_CD:
			for (unsigned int k = 0; k < num_training_data; k++)
				eval[k] = arg1[k] < 0 != arg2[k] < 0 ? arg3[k] : arg4[k];
			break;
		case MEP_OP_FMOD:
			for (unsigned int k = 0; k < num_training_data; k++)
				if (arg2[k] == 0) {
					prg[i].op = (int)actual_enabled_variables[mep_unsigned_int_rand(seed, 0, num_actual_variables)];   // the gene is mutated into a terminal, I can also put a constant here!!!!!!!!!!!!!!!
					break;
				}
				else {
					eval[k] = arg1[k] % arg2[k];
				}
			
			break;

		default:  // a constant
			if (prg[i].op >= (int)num_total_variables)
				if (line_of_constants[prg[i].op - num_total_variables] == -1) {
					line_of_constants[prg[i].op - num_total_variables] = (int)i;
					unsigned int constant_index = (unsigned int)prg[i].op - num_total_variables;
					for (unsigned int k = 0; k < num_training_data; k++)
						eval[k] = long_constants[constant_index];// why do I keep the same constant for an entire row??????
				}

			break;
		}
	}
	errno = 0;
}
//---------------------------------------------------------------------------

// 660
