/**
 * Include files
 */
var fs 	= require('fs');			///< file system module

/**
 *	Debug
 *
 * @author Vicente Ferrer
 * @lastmodify 120214 by Vicente
 * @brief A module gives suport for debugging.
 */

/**
 * Public
 */

/**
 * @brief Ennumeration of verbose modes.
 */ 
var verbose_mode = {
	stdout 	: 0,
	file 	: 1,
	remote 	: 2
};

/**
 * Private
 */
var debug_verbose_mode = verbose_mode.stdout;	///< Current verbose mode

/**
 * @brief Set the current verbose mode.
 * @return {void}
 */
function set_verbose_mode(value) {
	debug_verbose_mode = value;
}

/**
 * @brief Log a message into specified output.
 * @return {void}
 */
function log_array_message(args) {
	var result = '';
		
	// format arguments
	for (var i = 0; i < args.length; ++i) {
		result += args[i].toString() + ' ';
	}

	// check verbose mode
	switch (debug_verbose_mode) {
		case debug_verbose.stdout : {
			// print formatted result to console
			console.log(result);
			break;
		}

		case debug_verbose.file : {

			break;
		}

		case debug_verbose.remote : {

			break;
		}
	}
}

/**
 * @brief Log a message (closure).
 * @return {void}
 */
function log_message() {
	// splice arguments
	var args = Array.apply(null, arguments);

	// log arguments converted to an array		
	log_array_message(args);
}

/**
 * Public
 */
exports.verbose 		= verbose_mode;
exports.verbose_mode	= set_verbose_mode;
exports.log_array		= log_array_message;
exports.log 			= log_message;
