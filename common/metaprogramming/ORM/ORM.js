// npm install mysql
var mysql = require('mysql');

var options = {
  database: 'aocdbfinal',
  printOut: true          // This will print out the columns and foreign keys
}

var connection = mysql.createConnection({
  host: 'localhost',
  user: 'root',
  password: 'asdasd',
  database: options.database
});

connection.connect();

var tables = [];
var columns = [];

var foreignKeys = [];


connection.query('select TABLE_NAME, COLUMN_NAME, COLUMN_TYPE from information_schema.columns where table_schema = "' + options.database + '" order by table_name,ordinal_position', function (err, rows, fields) {
  if (err) throw err;

  for (var index = 0; index < rows.length; index++) {
    var element = rows[index];
     
    var tableName = element.TABLE_NAME;
    var columnName = element.COLUMN_NAME;
    
    var columnUnsigned = false;
    
    var columnType = element.COLUMN_TYPE.split("(");
       
            
       if (typeof columnType[1] == 'string') {
          // Get the type number
          var columnTypeNumber = columnType[1].split(")");
        
          // Get column's unsigned value
          if (columnTypeNumber[1] === ' unsigned') {
            columnUnsigned = true;
          }  
       }else{
         // If there is no type value set it to 0
         columnTypeNumber[0] = 0;
       }
       
          columns.push({tableName: tableName, columnAttributes: {
          columnName: columnName, 
          columnType: columnType[0], 
          columnTypeNumber: columnTypeNumber[0], 
          columnUnsigned: columnUnsigned }} );
         
       }
    
       if(options.printOut)
       {
         console.log(columns);
       }
 
});



connection.query('SELECT ke.constraint_name constraintName, ke.table_name parentTableName , ke.column_name parentColumnName, ke.referenced_table_name childTableName , ke.referenced_column_name childColumnName FROM  information_schema.KEY_COLUMN_USAGE ke WHERE  ke.referenced_table_name IS NOT NULL AND ke.CONSTRAINT_SCHEMA = "' + options.database + '" ORDER BY  ke.referenced_table_name;', function (err, rows, fields) {
  if (err) throw err;

  for (var index = 0; index < rows.length; index++) {
    var row = rows[index];
    
    foreignKeys.push({
      constraintName: row.constraintName,
      parentTableName: row.parentTableName,
      parentColumnName: row.parentColumnName,
      childTableName: row.childTableName,
      childColumnName: row.childColumnName
    });
  }
      
  if(options.printOut)
    {
      console.log(foreignKeys);
    }
});




connection.end();
