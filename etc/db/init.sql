DROP TABLE IF EXISTS os CASCADE;
DROP TABLE IF EXISTS app CASCADE;
DROP TABLE IF EXISTS updates CASCADE;
DROP TABLE IF EXISTS user_type CASCADE;
DROP TABLE IF EXISTS "user" CASCADE;
DROP TABLE IF EXISTS material CASCADE;
DROP TABLE IF EXISTS client CASCADE;
DROP TABLE IF EXISTS printer CASCADE;
DROP TABLE IF EXISTS machine CASCADE;
DROP TABLE IF EXISTS worker CASCADE;
DROP TABLE IF EXISTS reason CASCADE;
DROP TABLE IF EXISTS product_type CASCADE;
DROP TABLE IF EXISTS package_type CASCADE;
DROP TABLE IF EXISTS operation CASCADE;
DROP TABLE IF EXISTS task CASCADE;
DROP TABLE IF EXISTS image CASCADE;
DROP TABLE IF EXISTS event CASCADE;
DROP TABLE IF EXISTS log CASCADE;
DROP TABLE IF EXISTS production CASCADE;
DROP TABLE IF EXISTS survey CASCADE;
DROP TABLE IF EXISTS chat CASCADE;


CREATE TABLE os
(
    id SERIAL,
    name varchar(200),
    CONSTRAINT pkey_os PRIMARY KEY (id)
);

CREATE TABLE app
(
    id SERIAL,
    name varchar(200),
    CONSTRAINT pkey_app PRIMARY KEY (id)
);


CREATE TABLE updates
(
    id SERIAL,
    id_app int,
    id_os int,
    name varchar(200),
    dt timestamp,
    whatsnew text,
    data bytea,
    CONSTRAINT pkey_updates PRIMARY KEY (id)
);


CREATE TABLE user_type
(
  id SERIAL,
  "name" character varying(200),
  CONSTRAINT pkey_user_type PRIMARY KEY (id)
);

CREATE TABLE "user"
(
  id SERIAL,
  "name" character varying(200),
  "pass" character varying(200),
  id_user_type int,
  is_deleted boolean,
  CONSTRAINT pkey_user PRIMARY KEY (id)
);


CREATE TABLE material
(
  id SERIAL,
  "name" character varying(200),
  CONSTRAINT pkey_material PRIMARY KEY (id)
);

CREATE TABLE client
(
  id SERIAL,
  "name" character varying(100),
  CONSTRAINT pkey_client PRIMARY KEY (id)
);

CREATE TABLE printer
(
  id SERIAL,
  "name" character varying(100),
  ip character varying(15),
  CONSTRAINT pkey_printer PRIMARY KEY (id)
);

CREATE TABLE machine
(
  id SERIAL,
  "type" smallint,
  "name" character varying(100),
  ip character varying(15),
  id_printer int,
  "mac" character varying(20),
  worker_id integer DEFAULT 0,
  CONSTRAINT pkey_machine PRIMARY KEY (id)
);

CREATE TABLE worker
(
  id SERIAL,
  id_internal int NOT NULL UNIQUE,
  "name" character varying(100),
  pin character varying(4),
  machines integer[],
  is_deleted  boolean,
  CONSTRAINT pkey_worker PRIMARY KEY (id)
);

CREATE TABLE reason
(
    id SERIAL,
    id_machine int,
    "desc" character varying(200),
    CONSTRAINT pkey_reason PRIMARY KEY (id)
);

CREATE TABLE product_type
(
  id SERIAL,
  "name" character varying(20),
  CONSTRAINT pkey_product_type PRIMARY KEY (id)
);

CREATE TABLE package_type
(
  id SERIAL,
  "name" character varying(20),
  CONSTRAINT pkey_package_type PRIMARY KEY (id)
);

CREATE TABLE operation
(
  id SERIAL,
  "name" character varying(20),
  CONSTRAINT pkey_operation PRIMARY KEY (id)
);


CREATE TABLE task
(
    id SERIAL,
    id_client int,
    id_material int,
    id_machine int,
    quantity int,
    remains int,
    circulacions int,
    status smallint,
    product text,
    id_product_type int,
    id_package_type int,
    note text,
    dt timestamp,
    dt_exped timestamp,
    op_prev int,
    op_next int,
    CONSTRAINT pkey_task PRIMARY KEY (id)
);

CREATE TABLE image
(
    id SERIAL,
    id_task int,
    title character varying(200),
    data bytea,
    CONSTRAINT pkey_image PRIMARY KEY (id)
);


CREATE TABLE event
(
    id smallint NOT NULL UNIQUE,
    "name" character varying(200),
    CONSTRAINT pkey_event PRIMARY KEY (id)
);


CREATE TABLE log
(
    id SERIAL,
    id_event int,
    id_worker int,
    id_machine int,
    id_extra int,
    dt timestamp,
    "desc" character varying(200),
    CONSTRAINT pkey_log PRIMARY KEY (id)
);


CREATE TABLE production
(
    id SERIAL,
    dt timestamp,
    id_task int,
    id_worker int,
    summary boolean,
    circulacion int,
    waste_in float,
    waste_out float,
    waste_recycled float,
    control float,
    quantity_in float,
    quantity_out float,
    ctrl_msg int,
    CONSTRAINT pkey_production PRIMARY KEY (id)
);

CREATE TABLE survey
(
    id SERIAL,
    machine_type smallint,
    phase int,
    optional boolean,
    "desc" character varying(150),
    CONSTRAINT pkey_survey PRIMARY KEY (id)
);


CREATE TABLE chat
(
  id serial NOT NULL,
  status integer,
  machine_id integer,
  worker_id integer,
  sender text,
  time_send timestamp without time zone,
  text_send text,
  time_replied timestamp without time zone,
  text_replied text,
  CONSTRAINT pkey_chat PRIMARY KEY (id)
)
