<h1 align="center">Algoritmos de Busca e Ordenação em C</h1>

<p align="center">
Projeto desenvolvido para a disciplina de <b>Algoritmos II</b>.
</p>

<hr>

<h2>📌 Funcionalidades</h2>

<ul>
<li>Carregar arquivo de dados</li>
<li>Busca Linear</li>
<li>Busca Binária</li>
<li>Ordenação com múltiplos algoritmos</li>
<li>Geração de relatório de desempenho</li>
</ul>

<hr>

<h2>⚙️ Algoritmos Implementados</h2>

<table>
<tr>
<th>Algoritmo</th>
<th>Complexidade Média</th>
<th>Complexidade Pior Caso</th>
</tr>

<tr>
<td>Insertion Sort</td>
<td>O(n²)</td>
<td>O(n²)</td>
</tr>

<tr>
<td>Bubble Sort</td>
<td>O(n²)</td>
<td>O(n²)</td>
</tr>

<tr>
<td>Selection Sort</td>
<td>O(n²)</td>
<td>O(n²)</td>
</tr>

<tr>
<td>Merge Sort</td>
<td>O(n log n)</td>
<td>O(n log n)</td>
</tr>

<tr>
<td>Quick Sort</td>
<td>O(n log n)</td>
<td>O(n²)</td>
</tr>

<tr>
<td>Extra (Counting Sort)</td>
<td>O(n log n)</td>
<td>O(n log n)</td>
</tr>

</table>

<hr>

<h2>📂 Estrutura do Projeto</h2>

<pre>
.
├── main.c
├── funcoes.c
├── funcoes.h
└── README.md
</pre>

<hr>

<h2>🛠️ Compilação</h2>

<pre>
gcc -o main main.c funcoes.c
</pre>

<h2>▶️ Execução</h2>

<pre>
<strong>./main</strong> ou <strong>main.exe</strong>
</pre>

<hr>

<h2>📊 Medição de desempenho</h2>

<p>
O programa utiliza a API do Windows:
<b>QueryPerformanceCounter()</b>
para medir o tempo de execução dos algoritmos.
  <p align="center">
<img width="348" height="220" alt="log" src="https://github.com/user-attachments/assets/c59c3dd8-15f6-4b9f-b842-928660e771b4" />
</p>
</p>

<hr>

<h2>👨‍💻Feito por</h2>

<p>
Arthur Aizawa, Tiago Arthur, Nikolas Gouvêa, Samuel Freitas.
</p>
