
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

#include <fstream>
#include <iostream>

static const char*
str_ret_code( xbShort err ){
	switch (err) {
	case XB_NO_ERROR:
		return "Success";
	case XB_NO_MEMORY:
		return "Error when allocating memory";
	case XB_FILE_EXISTS:
		return "File Already Exists";
        case XB_OPEN_ERROR:
		return "Error when opening file";
	case XB_WRITE_ERROR:
		return "Error occured when writing to file";
	case XB_UNKNOWN_FIELD_TYPE:
		return "Field was not one of: XB_CHAR_FLD, XB_FLOAT_FLD, XB_NUMERIC_FLD, XB_DATE_FLD, XB_LOGICAL_FLD or XB_MEMO_FLD";
	case XB_ALREADY_OPEN:
		return "Can't open the same file twice";
	case XB_NOT_XBASE:
		return "Can't open non X-Base file with X-Base routines";
	case XB_INVALID_RECORD:
		return "Not a valid record";
	case XB_INVALID_OPTION:
		return "Not a valid option";
	case XB_READ_ERROR:
		return "Read Error";
	case XB_SEEK_ERROR:
		return "Could not position in file";
	case XB_NOT_FOUND:
		return "Record for key not found";
	case XB_INVALID_KEY:
		return "Invalid key argument given";
	case XB_KEY_NOT_UNIQUE:
		return "Trying to add a duplicate key for an unique index";
	case XB_INVALID_KEY_EXPRESSION:
		return "An invalid key expression given index";
	case XB_INVALID_KEY_TYPE:
		return "Invalid Key Type";
	case XB_INVALID_NODE_NO:
		return "Internal index error, notify tech support";
	case XB_NODE_FULL:
		return "Internal index error, notify tech support";
	case XB_INVALID_FIELDNO:
		return "Attempt to access invalid field number";
	case XB_INVALID_DATA:
		return "Invalid data encountered";
	case XB_NOT_LEAFNODE:
		return "Internal index error, notify tech support";
	case XB_LOCK_FAILED:
		return "Lock function failed";
	case XB_CLOSE_ERROR:
		return "Error closing file";
	case XB_INVALID_SCHEMA:
		return "Error with schema definition, check decimal points";
	case XB_INVALID_NAME:
		return "Invalid database name";
	case XB_INVALID_BLOCK_SIZE:
		return "Block size is invalid, must be increment of 512";
	case XB_INVALID_BLOCK_NO:
		return "Invalid block number used";
	case XB_NOT_MEMO_FIELD:
		return "Not a memo field";
	case XB_NO_MEMO_DATA:
		return "No memo data";
	case XB_EXP_SYNTAX_ERROR:
		return "Expression syntax error";
	case XB_PARSE_ERROR:
		return "Parse error in expression";
	case XB_NO_DATA:
		return "No data for expression";
	case XB_INVALID_FIELD:
		return "Invalid field in expression";
	case XB_INSUFFICIENT_PARMS:
		return "Insufficient paramaters for function";
	case XB_INVALID_FUNCTION:
		return "Invalid function encountered";
	default:
		return "Unknown";
	};
}
class mydbf : public xbDbf{
public:
	mydbf( xbXBase *xb ) :
		xbDbf( xb )
	{
	
	}

	xbUShort header_len(){
		return HeaderLen;
	}
};

inline void
strip_spaces( char *item ){
	int i = 0;
	for ( ; i < 15; ++i ){
		if ( ' ' == item[i] ) {
			item[i] = '\0';
			break;
		}
	}
	if ( 15 == i ){
		item[0]	 = '\0';
	};
}

struct eqstr {
	bool operator()(const char* s1, const char* s2) const {
		return strcmp(s1, s2) == 0;
	}
};

typedef gnu::hash_map<const char*, xbULong, gnu::hash<const char*>, eqstr> hash_t;
static hash_t items;
static mydbf *invt = 0;
static xbXBase *invt_low_level = 0;
static char *memory = 0;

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
			itm.price = invt->GetField( "PRICE4" );
			itm.price.Replace (" ","",true);
			return itm;
		} else {
			wxString msg = "Failed to seek to record ";
			msg << it->second << "\n Error = " << str_ret_code( invt->GetRecord( it->second ) );
			wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
			return item();
		}
	} else {
		wxString msg = "Item find failed for ";
		msg << src << "\nCurrent have " << items.size() << " items cached.";
		wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
		return item();
	}
	return item();
}



bool
item::initialize_cache( const wxString &dbf_loc ){

	
	if ( ! invt ) {
		invt_low_level = new xbXBase;
		invt = new mydbf ( invt_low_level );
	}
	xbShort rc =  invt->OpenDatabase ( dbf_loc.c_str() );
	if ( rc && rc != XB_NO_ERROR ) {
		wxString msg = "Could not open file\n";
		msg << dbf_loc << "\n Error = " << rc << " : " << str_ret_code( rc );
		wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
		return false;
	}

	wxBeginBusyCursor();

	invt->AutoLockOff(); // forget about locking

	if ( memory ) {
		delete [] memory;
	}
	memory = new char[ invt->NoOfRecords()*16 ];
	if ( ! memory ) {
		wxMessageBox("Failed to allocate enough memory to hold index\nPlease close some reboot and try again without as many programs running",
			     "Out of Memory",
			     wxICON_HAND | wxOK );
		return false;
	}

	bool ret_code = true;
	wxProgressDialog status("Initializing","Initializing Cache",invt->NoOfRecords(),0,
				wxPD_AUTO_HIDE | wxPD_CAN_ABORT | wxPD_ELAPSED_TIME | wxPD_ESTIMATED_TIME | wxPD_REMAINING_TIME );

	
	std::ifstream dbf;
	dbf.open( dbf_loc.c_str(), std::ios::binary | std::ios::in );
	if ( ! dbf ) {
		wxString msg = "Could not open file\n";
		msg << dbf_loc << "\nFor indexing";
		wxMessageBox(msg, "Error", wxICON_HAND | wxOK );
		return false;
	}

	dbf.seekg( invt->header_len()+1, std::ios::beg);
	xbShort rec_len = invt->GetRecordLen();
	xbULong row=0;
	unsigned long pos = 0;
	while ( ! dbf.eof() ){
	
		char *item = &memory[ pos ];
		dbf.read( item, 15 );
		strip_spaces( item );
		items[item]=++row;

		dbf.seekg( rec_len-15, std::ios::cur );
		if ( ! ( row%1000 ) ){
			if ( ! status.Update( row ) ) {
				ret_code = false;
				break;
			}
		}
		pos += 15;
	}

// 	if ( XB_NO_ERROR == invt->GetFirstRecord() ){
// 		xbULong row=0;
// 		do {
// 			char *tmp = new char[16];
// 			strncpy(tmp, invt->GetField( (short int) 0 ) , 15);
// 			tmp[16]='\0';
// 			items[tmp]=row++;
// 			if ( ! ( row%100 ) ){
// 				if ( ! status.Update( row ) ) {
// 					ret_code = false;
// 				}

// 			}
// 		} while  ( ret_code &&  XB_NO_ERROR == invt->GetNextRecord() );
// 	} else {
// 		ret_code = false;
// 	}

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
	delete [] memory;
	memory = 0;
}

bool
item::ok() const {
	return ! code.empty();
}
