# Scout

The components for source analysis, both Scout and the individual parsers, can be
integrated into your own applications.

In principle, the parsers examine only *one* file each time they are called.
Scout, on the other hand, takes care of sessions, caches, buffers and so on. An
IDE will therefore usually &raquo;talk&laquo; to the Scout commodity; for simpler
needs, it can make sense to call a parser directly.

In both cases, requests and answers are exchanged as JSON, so your own application
needs at least a JSON parser.

## Using Scout through ARexx

Scout provides the ARexx port `TINYDEV_SCOUT`. The following script analyses a
single file and prints its symbols as JSON:

    /* Show the symbols of a file */
    OPTIONS RESULTS
    ADDRESS 'TINYDEV_SCOUT'
    'SYMBOLS FILE "Work:Hello/hello.c"'
    IF RC = 0 THEN SAY RESULT
    ELSE DO
        'ERROR'
        SAY 'Error:' RESULT
    END

Scout has to be running already. For a whole project, first open a session, whose
number is given with all further commands:

    'OPEN "Work:Hello"'
    'SYMBOLS SESSION 1'
    'DEFINITION SESSION 1 FILE "Work:Hello/hello.c" LINE 5 COLUMN 3'
    'CLOSE 1'

The number of the session is in the answer to `OPEN`; in the example it is 1. All
commands are listed in the [Scout reference](../11-reference/02-scout.md).

## Calling a parser directly

Parsers are simple Shell programs that read JSON requests from the standard
input. You can find out more in
[Extending TinyDev](../07-extending-tinydev.md).
