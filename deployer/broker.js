/**
 * Include files
 */
var fs      = require('fs');          ///< file system module
var zmq     = require('zmq');         ///< zmq network module
var q       = require('q');           ///< q promise module
var debug   = require('./debug.js');  ///< debug module


/**
 *  Broker
 *
 * @author Vicente Ferrer
 * @lastmodify 120214 by Vicente
 * @brief A module that runs autoupdater's broker middelware.
 */
var Broker = Broker || (function(frontend_port, backend_port) {
  /**
   * Private
   */
  var frontend_port_  = 0;              ///< Remote port of clients
  var backend_port_   = 0;              ///< Remote port of workers
  var client_list_    = new Array();    ///< List of registered users
  var worker_list_    = new Array();    ///< List of registered workers

  /**
   * Private constants
   */
  var default_remote_protocol_addr  = 'tcp://*';
  var default_remote_frontend_port  = parseInt('A0C', 16) + 1;
  var default_remote_backend_port   = parseInt('A0C', 16) + 2;

  /**
   * Private methods
   */

  var bind = (function() {
    // bind sockets to ports (sync)
    frontend_.bindSync(default_remote_protocol_addr + ':' + frontend_port_);
    backend_.bindSync(default_remote_protocol_addr + ':'+ backend_port_);

    // bind frontend recv callback
    frontend_.on('message', function() {
      handle_frontend_incoming_data(Array.apply(null, arguments)).then(function(result) {



      }, function(error) {
        // show error mesage
        debug.log(error);

        // close socket
        frontend_.close();
      });
    });

    // bind backend recv callback
    backend_.on('message' function() {
      handle_backend_incoming_data(Array.apply(null, arguments)).then(function(result) {

        
        
      }, function(error) {
        // show error mesage
        debug.log(error);

        // close socket
        backend_.close();
      });
    });
  });


// todo

});

