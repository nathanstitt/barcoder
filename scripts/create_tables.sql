\connect template1

drop database ezinvt;

create database ezinvt;

\connect ezinvt

create sequence items_seq;
create table items (
	id integer default nextval('items_seq') primary key,
	code text not null,
	descrip text not null,
	onhand integer not null
);
create index items_indx1 on items(onhand);
create index items_indx2 on items(code);

create sequence invt_count_seq;
create table invt_count (
	id integer default nextval('invt_count_seq') primary key,
	item integer not null references items(id)
		on delete cascade 
		on update cascade,
	num integer not null,
	entered datetime default now() not null
);

create index invt_count_indx1 on invt_count(num);
create index invt_count_indx2 on invt_count(item);


