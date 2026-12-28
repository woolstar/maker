
#include <SoftwareSerial.h>
#include "Wire.h"

int   Xpos, Ypos ;

int	read() {
	char tmpbuf[10] ;
	char * p = tmpbuf ;
	for ( int i = 8 ; ( i -- ) ; p ++ ) { * p= Serial.read() ; }
	* p = 0 ;
	return atoi( tmpbuf ) ;
}

struct	magnet
{
	int pin ;
	int x, y ;
}

magnet Magnets[] = {
	{ 32,	4, 3 },
	{ 33,	1, 23 },
	{ 34,	3, 40 },
	{ 35,	16, 3 },
	{ 36,	13, 23 },
	{ 37,	15, 40 },
	{ 38,	28, 3 },
	{ 39,	25, 23 },
	{ 31,	27, 40 },
	{ 30,	40, 3 },
	{ 28,	37, 23 },
	{ 29,	39, 40 },
	{ 0, 0, 0 }  ## magic end
	} ;

bool	near( magnet * m )
{
	const static int deviation = 1 ;
	int dx = abs( Xpos - m-> x ) ;
	int dy = abs( Ypos - m-> y ) ;

	return (( dx <= deviation ) && ( dy <= deviation )) ;
}

void	setup() {
	Serial.begin( 115200 ) ;
	for ( magnet * m = Magnets ; ( m-> pin ) ; m ++ ) {
		pinMode( m-> pin, OUTPUT ) ;
	}
}

void	loop() {

	if ( Serial.available() > 8 ) {
		char c = Serial.read() ;

		switch ( c ) {
			case 'X':  Xpos= read() ;  break ;
			case 'Y':  Ypos= read() ;  break ;
		}
	}

	for ( magnet * m = Magnets ; ( m-> pin ) ; m ++ ) { digitalWrite( m-> pin, near( m ) ? HIGH : LOW ) ; }
}

