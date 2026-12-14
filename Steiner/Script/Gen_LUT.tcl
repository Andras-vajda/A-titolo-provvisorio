#!/usr/bin/env tclsh

proc parse_csv_files {folder_path} {
    set files [lsort [glob -nocomplain -directory $folder_path *.csv]]
    set lut {}
    array set terne {}
    
    foreach file $files {
        set fp [open $file r]
        set header [gets $fp]
        set fields [split $header ","]
        set v [lindex $fields 3]
        set td [lindex $fields 4]
        if {$v < 7 || $v > 99 || $v == 9 || $v%6 ni {1 3} ||
            $td != $v/6 || [info exists terne($v)]} {error $file}
        lappend lut "$v $td"
        
        while {[gets $fp line] >= 0} {
            if {![regexp {^[0-9]+,[0-9]+,[0-9]+$} $line]} {error $file}
            set values [split $line ","]
            lappend terne($v) "[lindex $values 0] [lindex $values 1] [lindex $values 2]"
        }
        close $fp
        if {[llength $terne($v)] != $td} {error $file}
    }
    if {![llength $lut]} {error "CSV assenti"}
    return [list [lsort -integer -index 0 $lut] [array get terne]]
}

proc generate_c_header {lut terne output_file} {
    set fp [open $output_file w]
    puts $fp {#ifndef _STS_Cyclic_h_
 #define _STS_Cyclic_h_

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

#define MOD(a, b) (((a) % (b) + (b)) % (b))
#define INFTY UINT_MAX

#define MAX_V 100
#define MAX_TERNE 2000
#define MAX_DIFF 16
}
    puts $fp "#define MAX_LUT [llength $lut]"
    puts $fp "const unsigned int LUT\[MAX_LUT\]\[2\] = {"
    foreach pair $lut { puts $fp "   {[join $pair ,]}," }
    puts $fp "};"
    puts $fp {typedef struct { unsigned int a, b, c; } Terna_t;}
    puts $fp "const Terna_t TERNE_PELTESOHN\[MAX_LUT\]\[MAX_DIFF\] = {"
    array set dati $terne
    foreach pair $lut {
        set v [lindex $pair 0]
        puts $fp "   {"
        foreach t $dati($v) { puts $fp "      {[join $t ,]}," }
        puts $fp "   },"
    }
    puts $fp "};"
    puts $fp "#endif"
    close $fp
}

set folder_path [file join [file dirname [info script]] data]
set result [parse_csv_files $folder_path]
set lut [lindex $result 0]
set terne [lindex $result 1]
generate_c_header $lut $terne "STSC_LUT.h"
puts "STSC_LUT.h generato con successo!"
