//
// THIS IS FOR TESTING ONLY, IT IS NOT USED ON RELEASES
//

init()
{
    level thread watch_dvars();
}

watch_dvars()
{
    while ( 1 )
    {
        // new level notify introduced by dvar watcher experiment
        level waittill( "dvar_modified", dvar_name, old_value, new_value );

        msg = "(GSC) Dvar modified: " + dvar_name + " (" + old_value + " -> " + new_value + ")";
        iPrintLn( msg );
    }
}