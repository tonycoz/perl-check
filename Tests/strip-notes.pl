#!perl
use v5.36;

my $skip_me = shift
    or die "$0: Missing include prefix\n";
my $in_skip = 0;
while (<STDIN>) {
    if (/^\Q$skip_me/) {
        #print "Skip start $_";
        ++$in_skip;
        next;
    }
    elsif ($in_skip && /^ /) {
        #print "In skip $_";
        next;
    }
    $in_skip = 0;
    print;# ">$_";
}
