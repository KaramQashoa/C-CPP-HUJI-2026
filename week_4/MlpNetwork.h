 // MlpNetwork.h
#ifndef MLPNETWORK_H
#define MLPNETWORK_H
#define MLP_SIZE 4

//******** Don't touch the next lines! ********
#include "Dense.h"

const matrix_dims img_dims = {28, 28};
const matrix_dims weights_dims[] = {{128, 784},
									{64,  128},
									{20,  64},
									{10,  20}};
const matrix_dims bias_dims[] = {{128, 1},
								 {64,  1},
								 {20,  1},
								 {10,  1}};
/**
 * @struct digit
 * @brief Identified (by Mlp network) digit with
 *        the associated probability.
 * @var value - Identified digit value
 * @var probability - identification probability
 */
typedef struct digit {
	unsigned int value;
	float probability;
} digit;
//******** From now-on you can write your code ********

// Insert MlpNetwork class here...

class MlpNetwork {

	Dense m_layers[MLP_SIZE];

	public:

	// Constructor
	MlpNetwork(Matrix weights[], Matrix biases[], ActFunc acts[]);

	// Operator()
	digit operator()(const Matrix& img) const;

};

#endif // MLPNETWORK_H