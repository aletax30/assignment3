#include "utils.cc"

void initialize_positions(std::vector<std::vector<double>> & positions, 
                          std::mt19937 & generator) {

    for (std::vector<double> & position: positions){
        set_random_position(position, generator);
    }
}

void communicate_other_bees_position(const std::vector<std::vector<double>> & send_positions, 
                                     std::vector<std::vector<double>> & receive_positions,
                                     const std::vector<int> & receive_bee_idx,
                                     const int & local_num_bees, 
                                     const int & num_bees,
                                     const int & rank) {

    // This function manages the communication of other bees’ positions during both the employed and onlooker bee phases. 
    // Specifically, the vector send_positions contains the current positions of the local_bees, while receive_positions 
    // is used to store the (local) positions of the other bees. Moreover, receive_bee_idx is an $N$-dimensional vector 
    // that stores the global IDs of the bees required by each global_bee, namely index $k$ in (2). 
    // Recall that bees are block-partitioned across the ranks and that the positions of all bees should never be shared with all other bees; 
    // only the positions of the required bees must be communicated.

    /// YOUR CODE GOES HERE ///
}

void evaluate_and_update(const std::vector<std::vector<double>> & positions_to_evaluate,
                         std::vector<std::vector<double>> & current_positions,
                         std::vector<double> & current_OF_value,
                         std::vector<int> & trials,
                         const int & rank) {

    // This function computes the objective function value for each local_bee, updates the trial counter, and updates the 
    // current position and objective function value whenever the greedy selection criterion is satisfied.
    
    /// YOUR CODE GOES HERE ///
}

void find_new_position(const std::vector<std::vector<double>> & current_positions,
                       std::vector<std::vector<double>> & other_bee_positions,
                       const int & local_num_bees,
                       std::mt19937 & generator) {

    std::uniform_int_distribution<int> int_distribution(0, dim-1);
    std::uniform_real_distribution<double> real_distribution (-1,1);

    int update_dim;
    double rand_factor;

    for (std::size_t local_bee = 0; local_bee < local_num_bees; ++local_bee){
        update_dim = int_distribution(generator);
        rand_factor = real_distribution(generator);

        other_bee_positions[local_bee][update_dim] = current_positions[local_bee][update_dim] + rand_factor*(current_positions[local_bee][update_dim] - other_bee_positions[local_bee][update_dim]);
        other_bee_positions[local_bee][update_dim] = std::max(lb, other_bee_positions[local_bee][update_dim]);
        other_bee_positions[local_bee][update_dim] = std::min(ub, other_bee_positions[local_bee][update_dim]);

        for (std::size_t d = 0; d < dim; ++d){
            if (d != update_dim)
                other_bee_positions[local_bee][d] = current_positions[local_bee][d];
        }
    }
}

void share_other_bees_position(const std::vector<std::vector<double>> & current_positions,
                               const std::vector<int> & local_receive_bee_idx,
                               std::vector<std::vector<double>> & receive_positions,
                               const int & local_num_bees,
                               const int & num_bees,
                               const int & rank) {

    // This function manages the retrieval of the other bees’ indices and the communication of their positions, 
    // given the indices $k$ selected by the local_bees.
    
    // Collect all IDs of required bees' positions
    /// YOUR CODE GOES HERE ///

    // Communicate other bees' positions
    /// YOUR CODE GOES HERE ///
}

void employed_bee_phase(std::vector<std::vector<double>> & current_positions, 
                        std::vector<double> & curr_OF_value, 
                        std::vector<int> & trials,
                        const int & local_num_bees,
                        const int & num_bees, 
                        const int & rank, 
                        std::mt19937 & generator){

    // This function implements the Employed Bee Phase. Specifically, 
    //      (i) each local_bee randomly selects another bee; 
    //      (ii) the positions of the selected bees are communicated; 
    //      (iii) new candidate positions are generated and evaluated, followed by the application of the greedy update mechanism.

    // For each bee, select another bee
    /// YOUR CODE GOES HERE ///

    // Share the information
    /// YOUR CODE GOES HERE ///

    // Find the new position to evaluate
    /// YOUR CODE GOES HERE ///
}

void onlookers_bee_phase(std::vector<std::vector<double>> & current_positions, 
                        std::vector<double> & curr_OF_value, 
                        std::vector<int> & trials,
                        const int & local_num_bees,
                        const int & num_bees, 
                        const int & rank, 
                        std::mt19937 & generator){

    // This function implements the Onlooker Bee Phase. Specifically, it 
    //      (i) computes the fitness of each bee and selects the source bee using the roulette-wheel mechanism; 
    //      (ii) shares the positions of the selected source bees; 
    //      (iii) performs the same steps as in the Employed Bee Phase.

    // Compute fitness and find the source
    /// YOUR CODE GOES HERE ///

    // Share source information
    /// YOUR CODE GOES HERE ///

    // Select another bee randomly
    /// YOUR CODE GOES HERE ///

    // Share the information
    /// YOUR CODE GOES HERE ///

    // Find the new position from source
    /// YOUR CODE GOES HERE ///

    // Update info
    /// YOUR CODE GOES HERE ///
}

void scout_bee_phase(std::vector<std::vector<double>> & current_positions,
                     std::vector<std::vector<double>> & best_positions, 
                     std::vector<double> & curr_OF_value,
                     std::vector<double> & best_OF_value, 
                     std::vector<int> & trials,
                     const int & local_num_bees,
                     const int & max_trials,
                     std::mt19937 & generator){

    // This function implements the Scout Bee Phase. Specifically, if trials >= max_trials for a bee, its position is randomly 
    // reinitialized and its trial counter is reset to zero.

    /// YOUR CODE GOES HERE ///
}

void abc_algorithm(const int & num_bees, 
                   const int & iter_num, 
                   const int & max_trials, 
                   const int & rank, 
                   const int & size) {

    // Initialization phase
    int local_num_bees = num_bees / size;
    std::mt19937 generator(rank);
    
    std::vector<double> init_list(dim);
    std::vector<std::vector<double>> local_current_positions(local_num_bees, init_list);
    initialize_positions(local_current_positions, generator);

    std::vector<double> local_curr_OF_value(local_num_bees, std::numeric_limits<double>::max());
    std::vector<int> trials(local_num_bees, 0);

    std::vector<std::vector<double>> local_best_positions(local_num_bees, init_list);
    std::vector<double> local_best_OF_value(local_num_bees, std::numeric_limits<double>::max());

    evaluate_and_update(local_current_positions, local_current_positions, local_curr_OF_value, trials, rank);

    // Main loop
    for (std::size_t iter = 0; iter < iter_num; ++iter){

        // Employed bees phase
        employed_bee_phase(local_current_positions, local_curr_OF_value, trials, local_num_bees, num_bees, rank, generator);

        // Onlookers bees phase
        onlookers_bee_phase(local_current_positions, local_curr_OF_value, trials, local_num_bees, num_bees, rank, generator);
        
        // Check of the best position
        for (std::size_t local_bee = 0; local_bee < local_num_bees; ++local_bee){
            if (local_curr_OF_value[local_bee] < local_best_OF_value[local_bee]){
                local_best_positions[local_bee] = local_current_positions[local_bee];
                local_best_OF_value[local_bee] = local_curr_OF_value[local_bee];
            }
        }

        // Scout bees phase
        scout_bee_phase(local_current_positions, local_best_positions, local_curr_OF_value, local_best_OF_value, trials, local_num_bees, max_trials, generator);
    }

    // Print the best
    print_best(local_best_positions, local_best_OF_value, local_num_bees, num_bees, rank);
}