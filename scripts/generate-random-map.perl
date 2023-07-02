#!/usr/bin/perl -w

if ((scalar @ARGV) != 2)
{
  print "Program takes two arguments - maximum number of rows and columns.\n";
  print "Density decided on random.\n";
  exit;
}

my $x = int(rand($ARGV[0]));
my $y = int(rand($ARGV[1]));
my $density = int(rand($y)*2);
my $i = 0;
my $j = 0;

print $y . "\n";
#print $density . "\n";

while ($i < $y)
{
  $j = 0;
  while ($j < $x)
  {
    if (int(rand($y)*2) < $density)
    {
      print "o";
    }
    else
    {
      print ".";
    }
    $j++;
  }
  print "\n";
  $i++;
}
