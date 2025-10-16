#!/bin/bash

DB_FILE="users.db"

if [ -f "$DB_FILE" ]; then
  echo "Eliminando base de datos existente..."
  rm "$DB_FILE"
fi

echo -e "Creando base de datos y tabla USERS...\n"

sqlite3 "$DB_FILE" <<EOF
-- Crear tabla USERS
CREATE TABLE USERS (
    username TEXT PRIMARY KEY NOT NULL,
    password TEXT NOT NULL
);

-- Insertar usuarios de ejemplo
INSERT INTO USERS (username, password) VALUES ('user1', 'pass1');
INSERT INTO USERS (username, password) VALUES ('user2', 'pass2');
INSERT INTO USERS (username, password) VALUES ('user3', 'pass3');
INSERT INTO USERS (username, password) VALUES ('user4', 'pass4');

-- Mostrar usuarios creados
SELECT * FROM USERS;
EOF

echo -e "\nBase de datos inicializada correctamente."

