/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _ITEM_H_
#define _ITEM_H_
#include <wx/wx.h>

class item {
public:
	static bool initialize_cache( const wxString &dbf_location );
	static void shutdown_cache();

	static item find( const wxString &code );

	bool ok() const;
        wxString code;
        wxString descrip;
        wxString um;
        wxString price;

private:


};

#endif // _ITEM_H_
