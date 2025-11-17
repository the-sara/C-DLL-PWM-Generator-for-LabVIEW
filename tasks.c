#include <stdio.h>
#include <stdbool.h>
#include <windows.h>  // For Sleep()

static bool run = false;
static int pwm_count = 0;
static int pwm_max_count ;// Resolution of PWM
static double threshold ;    // Default threshold (0 to 1)
static int frequency;     // Default frequency in Hz

// starting task: initialize PWM parameters
__declspec(dllexport) int starting_task(double input_threshold, int input_frequency, int resolution)
{
    pwm_count = 0;
    threshold = input_threshold;      // Set threshold (0.0 to 1.0)
    frequency = input_frequency;      // Set PWM frequency
    pwm_max_count = resolution;       // Set PWM resolution
    run = true;
    return 1;
}

// running task: generates PWM value (0 or 1) based on analog input
// analog_input should be normalized between 0.0 and 1.0
__declspec(dllexport) int running_task(double analog_input, int trm_flag,int run_flag)
{
    if (!run_flag|| trm_flag) return 0;

    int pwm_output = 0;

    // Compare analog input with threshold
    if (analog_input >= threshold) {
        pwm_output = 1; // Output HIGH
    } else {
        pwm_output = 0; // Output LOW
    }

    // Increment PWM counter for frequency control
    pwm_count++;
    if (pwm_count >= pwm_max_count) pwm_count = 0;

    // Simulate PWM period (basic approximation using Sleep)
    int period_ms = 1000 / frequency; // Period in milliseconds
    Sleep(period_ms / pwm_max_count); // Wait a fraction of the period

    return pwm_output;
}

// termination task: stops PWM generation
__declspec(dllexport) int termination_task(int trm_trigger)
{
    if (trm_trigger) run = false;
    return trm_trigger;
}
