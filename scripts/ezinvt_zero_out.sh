#!/bin/sh


COMPANY="2"
BASE_URL="http://sbt:nejiwj9@kcstore.allmed.net"

while getopts u:c: opt
do
    case "$opt" in
      c)  COMPANY="$OPTARG";;
      u)  BASE_URL="$OPTARG";;
      \?)		# unknown flag
      	  echo >&2 \
	  "usage: $0 [-s sono to set qty to ] [-u base url to download from ]"
	  exit 1;;
    esac
done

LINE="-------------------------------------------------"

echo $LINE
echo "Now downloading: $BASE_URL/ARDATA$COMPANY/ARINVT0$COMPANY.DBF"
echo $LINE
curl {$BASE_URL}/ARDATA$COMPANY/ARINVT0$COMPANY.DBF > /tmp/arinvt.dbf
echo $LINE
echo "Now importing -- this will take a (very) long time"
echo $LINE
sleep 2
dbf2pg -f  -vv -t arinvt -c  -d ezinvt /tmp/arinvt.dbf

psql ezinvt -a -c "delete from items"

psql ezinvt -a -c "select setval('items_seq',1)"

psql ezinvt -a -c "insert into items select nextval('items_seq'), item, descrip2,onhand from arinvt where descrip2 != ''"

rm /tmp/arinvt.dbf

echo $LINE
echo Finished import
echo $LINE
