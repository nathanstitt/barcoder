/*
ITEM
CLASS
DESCRIP
COST
ONHAND
ONORDER
ALOC
WIP
PRICE
PRICE2
LEVEL2
PRICE3
LEVEL3
PTDQTY
YTDQTY
PTDSLS
YTDSLS
DISCRATE
UNITMS
CODE
SEQ
SEQ2
LDATE
LASTORDR
ORDERPT
ORDERQTY
SUPPLIER
VPARTNO
LEAD
GLLINK
DECNUM
TAXCODE
STKCODE
HISTORY
WEIGHT
REQ1
REC1
REQ2
REC2
REQ3
REC3
REQ4
REC4
REQ5
REC5
REQ6
REC6
LIST
DESCRIP2
CATEGORY
UNITMEASRE
AUTHOR
PUBLISHER
ISBN
PUBDISCONT
SIGNATURE
PRICE4
LEVEL4
PRICE5
LEVEL5
PRICE6
LEVEL6
GLEVEL1
GLEVEL2
GLEVEL3
GLEVEL4
GLEVEL5
GLEVEL6
SERIAL
SPRICE
*/

/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include <xbase/xbase.h>

#include <wx/progdlg.h>

#include "hash_map.h"
#include "item.h"


static wxString
error_str( xbShort err ){
	switch (err) {
	case XB_NO_ERROR:
		return "No error";
		break;
	case XB_LOCK_FAILED:
		return "Couldn't lock file";
		break;
	case XB_NOT_OPEN:
		return "File is not open";
		break;
	case XB_INVALID_RECORD:
		return "Invalid record number";
		break;
	case XB_WRITE_ERROR:
		return "Error writing to file";
		break;
	default:
		return "Unknown";
	};
}





struct eqstr {
	bool operator()(const char* s1, const char* s2) const {
		return strcmp(s1, s2) == 0;
	}
};

typedef gnu::hash_map<const char*, xbULong, gnu::hash<const char*>, eqstr> hash_t;
static hash_t items;
static xbDbf *invt = 0;
static xbXBase *invt_low_level = 0;

inline static void
trimmer( wxString &str ){
	str.Trim();
	str.Trim(true);
}

item
item::find( const wxString &code ){
	wxString src( code.Upper() );

	hash_t::iterator it = items.find( src.c_str() );
	if ( items.end() != it && invt ){
		xbShort rc = XB_NO_ERROR;
		if ( it->second ){
			rc = invt->GetRecord( it->second );
		} else {
			rc = invt->GetFirstRecord();
		}
		if ( XB_NO_ERROR == rc ){
			item itm;
			itm.code = src;
			itm.descrip = invt->GetField( "DESCRIP2" );
			trimmer( itm.descrip );
			itm.um = invt->GetField( "UNITMS" );
			trimmer( itm.um );
			itm.price = invt->GetField( "PRICE" );
			itm.price.Replace (" ","",true);
			return itm;
		} else {
			wxString msg = "Failed to seek to record ";
			msg << it->second << "\n Error = " << error_str( invt->GetRecord( it->second ) );
			wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
			return item();
		}
	} else {
		wxString msg = "Failed find item ";
		msg << src;
		wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
		return item();
	}
	return item();
}



bool
item::initialize_cache( const wxString &dbf_loc ){


	if ( ! invt ) {
		invt_low_level = new xbXBase;
		invt = new xbDbf( invt_low_level );
	}
	xbShort rc = invt->OpenDatabase( dbf_loc.c_str() );

	invt->AutoLockOff(); // forget about locking
	if ( rc != XB_NO_ERROR) {
		wxString msg = "Could not open file\n";
		msg << dbf_loc << "\n Error = " << rc;
		wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
		return false;
	}

	wxBeginBusyCursor();

	for ( hash_t::iterator it = items.begin(); it != items.end(); ++it ){
		delete ( it->first );
	}

	items.clear();

	bool ret_code = true;
	
	wxProgressDialog status("Initializing","Initializing Cache",invt->NoOfRecords(),0,
				wxPD_AUTO_HIDE | wxPD_CAN_ABORT | wxPD_ELAPSED_TIME | wxPD_ESTIMATED_TIME | wxPD_REMAINING_TIME );

	if ( XB_NO_ERROR == invt->GetFirstRecord() ){
		xbULong row=0;
		do {
			char *tmp = new char[16];
			strncpy(tmp, invt->GetField( (short int) 0 ) , 15);
			tmp[16]='\0';
			items[tmp]=row++;
			if ( ! ( row%100 ) ){
				if ( ! status.Update( row ) ) {
					ret_code = false;
				}
			}
		} while  ( ret_code &&  XB_NO_ERROR == invt->GetNextRecord() );
	} else {
		ret_code = false;
	}
 
	wxEndBusyCursor();
	
	return ret_code;
}

void
item::shutdown_cache(){
	if ( invt ){
		invt->CloseDatabase();	/* close database */
		delete invt;
		invt=0;
		delete invt_low_level;
		invt_low_level=0;
	}
	for ( hash_t::iterator it = items.begin(); it != items.end(); ++it ){
		delete ( it->first );
	}
}

bool
item::ok() const {
	return ! code.empty();
}
