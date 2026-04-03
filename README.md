# Morcegos

Esse é o código-fonte para um equipamento de auxílio a pessoas com baixa visão
ou cegueira completa, feito para a Olimpíada de Engenharia Biomédica de 2024 
conduzida pelo INATEL.

O dispositivo é composto por cinco membros e um centro de processamento.
Cada membro contém um sensor de distância ultrassônico HC-SR04, um buzzer e um
vibracall, enquanto o centro de processamento é o Arduino UNO preso ao corpo do
usuário e conectado a cada membro.

Periodicamente, cada membro mede a distância entre si e um possível objeto a
sua frente. A depender do valor medido, o buzzer e/ou o vibracall são acionados
para alertar o usuário da exitência de um obstáculo através do tato e da 
audição. Com isso, uma colisão e possível lesão podem ser evitadas.

- Projetado e implementado por João Pedro Lima.
- Montado por João Pedro Lima, Pedro Masaru Ivasaki, Arthur dos Anjos e outros.
