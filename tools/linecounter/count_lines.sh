#!/bin/bash

wc -l `find . -name '*.[asm|h|c|hpp|cpp|inl|cc|sh|js|html|css|sql|md|txt]'`

exit 0
