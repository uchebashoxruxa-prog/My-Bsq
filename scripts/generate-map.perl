#!/usr/bin/perl -w

if ((scalar @ARGV) != 3)
{
  #print "program x y density\n";
  print "Program takes two arguments - x and y.\n";
  print "Density decided on random.\n";
  exit;
}

my $x = $ARGV[0];
my $y = $ARGV[1];
#my $density = int(rand($y)*2);
my $density = $ARGV[2];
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
