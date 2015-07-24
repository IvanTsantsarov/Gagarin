/******************************************* INSERT AVAILABLE OS ***************************/
INSERT INTO os(name) VALUES( 'Linux');
INSERT INTO os(name) VALUES( 'Windows');

/******************************************* INSERT AVAILABLE APPLICATIONS ***************************/
INSERT INTO app(name) VALUES( 'Kiosk');
INSERT INTO app(name) VALUES( 'Admin');

/******************************************* INSERT 2 SOFWARE ENTRIES ***************************/
INSERT INTO updates( id_app, id_os, "name", dt, whatsnew, data) VALUES( '1', '1', 'QtKiosk', to_timestamp('25-06-2015 14:32:00', 'dd-mm-yyyy hh24:mi:ss'), 'initial', '<elf file>');
INSERT INTO updates( id_app, id_os, "name", dt, whatsnew, data) VALUES( '2', '1', 'QtAdmin', to_timestamp('25-06-2015 14:32:00', 'dd-mm-yyyy hh24:mi:ss'), 'initial', '<elf file>');
INSERT INTO updates( id_app, id_os, "name", dt, whatsnew, data) VALUES( '1', '2', 'QtKiosk.exe', to_timestamp('25-06-2015 14:32:00', 'dd-mm-yyyy hh24:mi:ss'), 'initial', '<exe file>');
INSERT INTO updates( id_app, id_os, "name", dt, whatsnew, data) VALUES( '2', '2', 'QtAdmin.exe', to_timestamp('25-06-2015 14:32:00', 'dd-mm-yyyy hh24:mi:ss'), 'initial', '<exe file>');

/****************************************** USERS ******************************************/
INSERT INTO user_type("name") VALUES('Администратор');
INSERT INTO user_type("name") VALUES('Конфигуратор');
INSERT INTO user_type("name") VALUES('Мениджър');
INSERT INTO user_type("name") VALUES('Посетител');
INSERT INTO user_type("name") VALUES('Супер админ');

/*pass is md5 sum*/
INSERT INTO "user"("name", "pass", id_user_type, is_deleted) VALUES('admin', '202cb962ac59075b964b07152d234b70', '1', 'false' ); /*pass=123*/
INSERT INTO "user"("name", "pass", id_user_type, is_deleted) VALUES('config', '202cb962ac59075b964b07152d234b70', '2', 'false' ); /*pass=123*/
INSERT INTO "user"("name", "pass", id_user_type, is_deleted) VALUES('manager', '202cb962ac59075b964b07152d234b70', '3', 'false' ); /*pass=123*/
INSERT INTO "user"("name", "pass", id_user_type, is_deleted) VALUES('user', '202cb962ac59075b964b07152d234b70', '4', 'false' ); /*pass=123*/
INSERT INTO "user"("name", "pass", id_user_type, is_deleted) VALUES('super', '9b5cfc01255fcbf1ef3249c2d146a76c', '5', 'false' ); /*mine*/


/****************************************** EVENTS ******************************************/
INSERT INTO event(id, "name") VALUES('0','Неизвестно събитие');
INSERT INTO event(id, "name") VALUES('1','Старт');
INSERT INTO event(id, "name") VALUES('2','Стоп');
INSERT INTO event(id, "name") VALUES('3','Системна грешка');
INSERT INTO event(id, "name") VALUES('4','Вход');
INSERT INTO event(id, "name") VALUES('5','Изход');
INSERT INTO event(id, "name") VALUES('6','Съобщение');
INSERT INTO event(id, "name") VALUES('7','Задача Избрана');
INSERT INTO event(id, "name") VALUES('8','Задача Стартирана');
INSERT INTO event(id, "name") VALUES('9','Задача Завършена');
INSERT INTO event(id, "name") VALUES('10','Задача Отказана');
INSERT INTO event(id, "name") VALUES('11','Подготовка Стартирана');
INSERT INTO event(id, "name") VALUES('12','Подготовка Завършена');
INSERT INTO event(id, "name") VALUES('13','Прекъсване Стартирано');
INSERT INTO event(id, "name") VALUES('14','Прекъсване Завършено');
INSERT INTO event(id, "name") VALUES('15','Зареждане на Суровина');
INSERT INTO event(id, "name") VALUES('16','Продукция');


/****************************************** SURVEYS ******************************************/
/* offprint = 1 */
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Прочетох технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Материалите отговарят изцяло на заложените в технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Попълнени записи (За мастила, лакове, контролни съобщения и т.н.)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Използвания лак отговаря изцяло на заложения в технологичната карта и е разбъркан');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Вискозитета нa лака отговаря на посочения на опаковката му');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Отпечатъкът отговаря визуално на еталона (мостра, пруферна разпечатка и др.)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Пасер');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Правилно позициониране на лаковата форма');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Механични настройки - събиране на листа');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Сушилни включени, ако са специфицирани данни-отговарят');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Талк ОК');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Системата разпръсква добре, ако са специфицирани данни-отговарят');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 1, 0, false, 'Данни от овлажняващата система OK');

/* hotprint = 2 */
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 2, 0, false,'Прочетох технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 2, 0, false,'Пасер');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 2, 0, false,'Плътен и чист отпечатък');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 2, 0, false,'Проверени 20 последователни листа за отсъствие на паразитен отпечатък');

/* Bonding = 3*/
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Запис в дневника за лепило');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма вътрешни слепвания');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма прекъсвания на лепилния шев');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма наранявания на опаковките от преминаването им през машината');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма натрупвания от лепило и др. замърсявания по транспортния път');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма зацапвания на опаковките от преминаването им по транспортния път');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма зацапвания на опаковките от преминаването им през машината');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 3, 0, false,'Няма необходимост от допълн. ръчна проверка');

/* Punching = 4 */
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 4, 0, false,'Прочетох технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 4, 0, false,'Пасер');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 4, 0, false,'Събиране, продреждане и др.');

/* Packing = 5 */
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 5, 0, false,'Опаковане според спецификация (ако има за артикула)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 5, 0, false,'Етикети и маркиране според изисквания');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 5, 0, false,'Спазени специфични изисквания(ако има такива)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 5, 0, false,'Фолиране, ъгли, капаци');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 5, 0, false,'Визуална крайна проверка на опаковането');

/* Straight = 6 */
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Прочетох технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Материалите отговарят изцяло на заложените в технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Попълнени записи (за мастила, лакове, контролни съобщения и т.н.)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Използвания лак отговаря изцяло на заложения в технологичната карта и е разбъркан');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Вискозитета н алака отговаря на посочения на опаковката му');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Отпечатъкът отговаря визуално на еталона (мостра, пруферна разпечатка и др.)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Пасер');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Правилно позоциониране на алаковата форма');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Механични настройки - събиране на листа');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Сушилни включени, ако са специфицирани данни-отговарят');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Талк ОК');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Системата разпръсква добре, ако са специфицирани данни-отговарят');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 6, 0, false,'Данни от овлажняващата система ОК');

/* Windows = 7 */
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Прочетох технологичната карта');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Материалите отговарят изцяло на заложените в технологичната карта ');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Попълнени записи (за мастила, лакове, контролни съобщения и т.н.)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Използвания лак отговаря изцяло на заложения в технологичната карта и е разбъркан');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Вискозитета на лака отговаря на посочения на опаковката му');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Отпечатъкът отговаря визуално на еталона (мостра, пруферна разпечатка и др.)');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Пасер');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Правилно позоциониране на алаковата форма');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Механични настройки - събиране на листа');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Сушилни включени, ако са специфицирани данни-отговарят');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Талк ОК');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Системата разпръсква добре, ако са специфицирани данни-отговарят');
INSERT INTO survey( machine_type, phase, optional, "desc") VALUES( 7, 0, false,'Данни от овлажняващата система ОК');

/****************************************** PRINTERS ******************************************/
INSERT INTO printer("name", ip) VALUES('DCP-7065DN','192.168.0.30');

/****************************************** MACHINES ******************************************/
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('1','R705','192.168.0.121', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('1','R706','192.168.1.101', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('1','R900','192.168.0.103', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','KBA 106','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BRAUSSE 2','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BRAUSSE 3','192.168.0.104', '1', '');

INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BOBST 4','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BOBST 5','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BOBST 6','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BOBST 106','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BOBST 106 NEW','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BRAUSSE HP','192.168.0.104', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','SBL','192.168.0.105', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','BOBST HP','192.168.0.105', '1', '');

INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','MASTERFOIL HP','192.168.0.105', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','ALPINA 110','192.168.0.105', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','VEGA SIRIO 82','192.168.0.105', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','DIANA PRO 114','192.168.0.105', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','KOHMAN','192.168.0.105', '1', '');

INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','CUTTER','192.168.0.105', '1', '');
INSERT INTO machine("type", "name", ip, id_printer, "mac") VALUES('2','HANDWORK','192.168.0.105', '1', '');

/****************************************** WORKERS ******************************************/
/********* PRINTING *********/
/* R705 */
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('11','ХРИСТО ЗДРАВКОВ','0000',    '{1}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('12','ПЛАМЕН КОШЕВ','0000',       '{1}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('13','КОСТАДИН МИЦАНКОВ','0000',  '{1}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('14','КРАСИМИР МИНКОВ','0000',    '{1}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('15','НИКОЛАЙ ЛАЛОВ','0000',      '{1}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('16','РАДОСЛАВ РОШЛЕВ','0000',    '{1}', 'false');

/* R706 */
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('21','ГЕОРГИ ТОМОВ','0000',   '{2}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('22','СТОЯН ДИМИТРОВ','0000', '{2}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('23','РУМЕН ПУЛЕВ','0000',    '{2}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('24','ИВАН ПАВЛОВ','0000',    '{2}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('25','МАВРИ ВАСИЛЕВ','0000',  '{2}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('26','ГРИГОР ЩЕРЕВ','0000',   '{2}', 'false');

/* R900 */
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('31','АТАНАС АТАНАСОВ','0000',    '{3}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('32','БОРИСЛАВ МИЛАДИНОВ','0000', '{3}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('33','ИВАН ТОНОВ','0000',         '{3}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('34','ТОДОР НИКОЛОВ','0000',      '{3}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('35','ДИМИТЪР ГАНЧЕВ','0000',     '{3}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('36','ДИМИТЪР ШИШКОВ','0000',     '{3}', 'false');

/* KBA 106 */
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('41','ПЕТЪР ПОЛИТОВ','0000',      '{4}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('42','ИЛИЯ ДЖУРОВ','0000',        '{4}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('43','НЕДЯЛКО ЗАПРЯНОВ','0000',   '{4}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('44','АТАНАС РУСЕВ','0000',       '{4}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('45','БОРИС СТАНЕВ','0000',       '{4}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('46','БОЯН СОПАДЖИЕВ','0000',     '{4}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('47','ЯНКО КОСТАДИНОВ','0000',    '{4}', 'false');

/********* HOT PRINT *********/
/* BOBST 104 */
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('51','НИКОЛА ХРИСТЕВ','0000',    '{5}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('52','КИРИЛ ЧИЛЕВ','0000',       '{5}', 'false');
INSERT INTO worker(id_internal, "name", pin, machines, is_deleted ) VALUES('53','ВАСИЛ МАРИНОВ','0000',     '{5}', 'false');


/****************************************** REASONS FOR INTERRUPT ******************************************/
INSERT INTO reason( id_machine, "desc" ) VALUES('1','ЛИПСА НА РЕЗЕРВЕН ВАЛЯК');
INSERT INTO reason( id_machine, "desc" ) VALUES('1','ЗАСЕДНАЛА ГУМА');
INSERT INTO reason( id_machine, "desc" ) VALUES('1','ЛИПСА НА ТАЛК');
INSERT INTO reason( id_machine, "desc" ) VALUES('1','ДРУГА ПРИЧИНА');

INSERT INTO reason( id_machine, "desc" ) VALUES('2','ЛИПСА НА РЕЗЕРВЕН ВАЛЯК');
INSERT INTO reason( id_machine, "desc" ) VALUES('2','ЗАСЕДНАЛА ГУМА');
INSERT INTO reason( id_machine, "desc" ) VALUES('2','ЛИПСА НА ТАЛК');
INSERT INTO reason( id_machine, "desc" ) VALUES('2','ДРУГА ПРИЧИНА');


/****************************************** OPERATION TYPES ******************************************/
INSERT INTO operation("name" ) VALUES('');
INSERT INTO operation("name" ) VALUES('Ръчен труд');
INSERT INTO operation("name" ) VALUES('Експедиция');
INSERT INTO operation("name" ) VALUES('КТ');
INSERT INTO operation("name" ) VALUES('КБА');
INSERT INTO operation("name" ) VALUES('SBL');
INSERT INTO operation("name" ) VALUES('Bobst ТП');
INSERT INTO operation("name" ) VALUES('Bobst 106');
INSERT INTO operation("name" ) VALUES('Bobst 6');
INSERT INTO operation("name" ) VALUES('Bobst 5');
INSERT INTO operation("name" ) VALUES('Bobst 4');
INSERT INTO operation("name" ) VALUES('R 900');
INSERT INTO operation("name" ) VALUES('R 705');
INSERT INTO operation("name" ) VALUES('R 705/УВ');
INSERT INTO operation("name" ) VALUES('Brausse ТП');
INSERT INTO operation("name" ) VALUES('Brausse 3');
INSERT INTO operation("name" ) VALUES('Brausse 2');


/****************************************** PRODUCT TYPES ******************************************/
INSERT INTO product_type("name" ) VALUES('Пачки');
INSERT INTO product_type("name" ) VALUES('Изрезки');
INSERT INTO product_type("name" ) VALUES('Етикети');
INSERT INTO product_type("name" ) VALUES('Кутии');

/****************************************** PACKAGE TYPES ******************************************/
INSERT INTO package_type("name" ) VALUES('-');
INSERT INTO package_type("name" ) VALUES('HLP');
INSERT INTO package_type("name" ) VALUES('RC');
INSERT INTO package_type("name" ) VALUES('Slim');
INSERT INTO package_type("name" ) VALUES('Сасиб');
INSERT INTO package_type("name" ) VALUES('КБД');
INSERT INTO package_type("name" ) VALUES('10 къса');
INSERT INTO package_type("name" ) VALUES('Странични');


/****************************************** MATERIALS ******************************************/
INSERT INTO material("name" ) VALUES('Копърлайт 124х76');
INSERT INTO material("name" ) VALUES('Картон 127х50');

/****************************************** CLIENTS ******************************************/
INSERT INTO client("name" ) VALUES('Булгартабак');
INSERT INTO client("name" ) VALUES('ЗЗ Варна');
INSERT INTO client("name" ) VALUES('Милка България');

/****************************************** TASKS ******************************************/
INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next)
            VALUES('2','2', '1', '400000', '400000','1', '1', 'Кутии за бонбони', '1', '2', 'някаква забележка', now(), now(), '8', '5' );
INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next)
        VALUES('1','1','1', '220000', '220000', '1', '1', 'Victory Black', '1', '3', 'просто забележка', now(), now(), '2', '5');
INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next)
                VALUES('1','2','1', '350000', '350000', '1', '1', 'Victory Ultra', '2', '1', 'без забележка', now(), now(), '9', '5');

INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next)
            VALUES('2','2', '2', '350000', '350000','1', '1', 'Кутии за памперси', '1', '2', 'някаква забележка', now(), now(), '6', '5');
INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next)
        VALUES('1','1','2', '380000', '380000', '1', '1', 'Victory Black Slim', '1', '3', 'просто забележка', now() , now(), '3', '5');
INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next)
                VALUES('1','2','2', '230000', '230000', '1', '1', 'Victory Ultra Light', '2', '1', 'без забележка', now(), now(), '2', '5');


