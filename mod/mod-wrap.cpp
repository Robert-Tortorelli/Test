#include <print>											// For std::println
#include <directxmath.h>									// For DirectX::XMConvertToRadians

float Float = 0.0f;											// Type float can only represent about 7 significant digits. Leading zeros (zeros to the left of the decimal point) are not counted as a significant digits.
int x = 0;

// This program was created to test using the fmod function (mod 360) to wrap a floating point value (variable Float) representing an angle from 0 - 359 then back to 0 in support of creating a 3D graphics rotation transformation matrix.
// Note that 0 and 360 are equivalent angles of rotation, and the angle 360 is avoided for this reason. This is accomplished by the use of mod 360 to generate 0 - 359 instead of mod 361 to generate 0 - 360.
// Wrapping, as opposed to increasing the angle indefinitely, is necessary to keep the angle within a desired range (in this case 0 to 359 degrees) for proper interpretation and to avoid potential numerical issues in calculations.
// For example, if an angle represented by a floating point variable is incremented indefinitely by a small constant float value then this angle will eventually attain a large value that, due to loss of precision, does not change in response to being incremented by the small constant, with the result that rotation ceases.
int main() {
	// Use the fmod function (the floating point mod function) to wrap and show the transition 0 - 359, then 0 twice, i.e., two full rotations.
	// The fmod function (the floating point mod function), as opposed to the % operator (the interger mod function), is used because fractional values (represented by type float) are used in program objRenderer.
	while (x <= 720) {										// 0 <= x <= 720 (720 = 2 x 360, where 360 is the modulus of the mod expression).
		std::println("{}", Float);
		// Increment Float by 1 degree and wrap it using mod 360.0f to keep it in the range 0 to 359 degrees.
		Float = fmod(Float + 1.0f, 360.0f);					// mod 360.0f gives 0 - 359, then 0. mod 361.0f gives 0 - 360, then 0.
		x += 1;												// 1 <= x <= 720 (721 ends the while loop).
	}
	std::println("{}", x);									// x = 721 (the while loop has ended)

	//***
	// The XMMatrixRotationY function takes radians, therefore the fmod function's parameters will be given as radians (alternatively the fmod's return value can be converted from degrees to radians).
	// The following notes discuss converting degrees to radians and the use of radians.
	//
	// Compare converting 360 degrees to radians using the DirectX::XMConvertToRadians(360.0f) function (using DirectXMath single precision float) vs 2 * 3.141592f (a C++ single precision float) vs 2 * 3.141592653589793 (using Wolfram Alpha (https://www.wolframalpha.com/) double precision float).
	// 1. Calculate 360 degrees to radians using DirectX::XMConvertToRadians(360.0f).
	Float = DirectX::XMConvertToRadians(360.0f);			// Calculate 360 degrees to radians using DirectXMath single precision float.
	std::println("{}", Float);								// = 6.2831855 (type float can only represent about 7 significant digits. This is more accurate than 2 * 3.141592f shown next)

	// 2. Calculate 360 degrees to radians as 2 * π where π = 3.141592.
	//   radians = degrees * π/180
	//   radians =     360 * π/180
	//   radians = 2 * π/1
	//   radians = 2 * π
	//   radians = 6.283184
	Float = 2 * 3.141592f;									// Calculate 360 degrees to radians as 2 * π using C++ single precision float.
	std::println("{}", Float);								// = 6.283184 (This is the least accurate method of the three methods shown here)

	// 3. Calculate 360 degrees to radians as 2 * π where π = 3.141592653589793.
	// Calculate 360 degrees to radians as 2 * π using Wolfram Alpha double precision float.
	// The result is shown here as a comment since Float is type float, which being single precision can only represent about 7 significant digits and hence could not perform this calculation to the desired precision. For simplicity (and to avoid introducing errors) I used Wolfram Alpha to calculate the value shown, instead of a C++ double precision float.
	// 2 * 3.141592653589793 = = 6.283185307179586			// This is the most accurate calculation but it exceeds what I need and it exceeds what a single precision float can represent.

	// Conclusion: Use the DirectX::XMConvertToRadians function to convert degrees to radians when using single precision float.

	/* Why do Float = DirectX::XMConvertToRadians(360.0f) and Float = 2 * 3.141592f return different values? Both are using C++ single precision float.
	 * Summary: XMConvertToRadians uses a more precise value for π than 3.141592f, so its result is closer to the true value of 2π.
	 *
	 * The difference is due to the precision of the value used for π (pi):
	 * DirectX::XMConvertToRadians(360.0f) computes 360.0f * (XM_PI / 180.0f), where XM_PI is defined as a float constant with many more significant digits: #define XM_PI 3.14159265358979323846f
	 * This provides higher precision for π within the limits of a float.
	 *
	 * 2 * 3.141592f uses a value for π, 3.141592f, with fewer significant digits that are truncated rather than rounded.
	 *
	 * Although type float can only represent about 7 significant digits, using more digits for π (as in XM_PI) gives a slightly more accurate result than the truncated 3.141592f. This is why the calculations differ by a small amount.
	*/
	//***

	/* Calculate degrees to radians conversion constants using Wolfram Alpha for maximum precision.
	 * radians = degrees * π/180
	 * π	 =          3.141592653589793
	 * π/180 =          0.017453292519943
	 * 0.0174532 =   1 * 0.017453292519943 (0.017453 radians =   1 degrees. The number of radians is rounded (not truncated) because type float can only represent about 7 significant digits)
	 * 6.265732  = 359 * 0.017453292519943 (6.265732 radians = 359 degrees. The number of radians is rounded (not truncated) because type float can only represent about 7 significant digits)
	 * 6.283185  = 360 * 0.017453292519943 (6.283185 radians = 360 degrees. The number of radians is rounded (not truncated) because type float can only represent about 7 significant digits)
	 * 6.300639  = 361 * 0.017453292519943 (6.300639 radians = 361 degrees. The number of radians is rounded (not truncated) because type float can only represent about 7 significant digits)
	 *
	 * Using Degrees: Float = fmod(Float + 1.0f     , 360.0f);	  // mod 360.0f    gives 0 - 359      , then 0 as desired.
	 * Using Radians: Float = fmod(Float + 0.017453f, 6.283185f); // mod 6.283185f gives 0 - 6.265732f, then 0 as desired.
	*/
	Float = 0.0f;
	// Float = fmod(Float + (0.05f * 0.0174532f), 6.283185f);	// fmod(0 degrees expressed in radians + (5% of 1 degree expressed in radians, i.e., 5% of 0.0174532 radians = 0.00087266 radians using Wolfram Alpha), 360 degrees expressed in radians).
	Float = fmod(0 + (0.0008727f), 6.283185f);				// Use the pre-calculated value of 0.00087266f radians rounded to 7 significant digits: 0.0008727f (the leading zero is not counted as a significant digit).
	std::println("{}", Float);								// = 0.0008727f radians (0.05 degrees in radians).
	Float = 6.265732;
	Float = fmod(Float, 6.283185f);							// fmod(359 degrees expressed in radians, 360 degrees expressed in radians).
	std::println("{}", Float);								// = 6.265732 radians (359 degrees in radians).
	Float = 6.283185;
	Float = fmod(Float, 6.283185f);							// fmod(360 degrees expressed in radians, 360 degrees expressed in radians).
	std::println("{}", Float);								// = 0 radians (0 degrees in radians).
}